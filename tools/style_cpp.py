"""Check the C++ files against the rules of docs/STYLE-CPP.md, used by check_style.py."""

import bisect
import difflib
import os
import re
import shutil
import string
import subprocess

# characters of an identifier or a number
IDENTIFIER_CHARACTERS = set(string.ascii_letters + string.digits + '_')

# C++ files with an ending that the course does not use
FOREIGN_ENDINGS = ('.hpp', '.hh', '.hxx', '.cc', '.cxx', '.inl', '.ipp', '.tpp')

# function in a header that returns a result, without the operators
RESULT_FUNCTION = re.compile(r'^\s*(?!(return|using|friend|explicit|void) )[A-Za-z_][\w:<>, ]* [&*]*[a-z]\w*\(')

# prefixes of a raw string literal
RAW_STRING_PREFIXES = ('u8R', 'uR', 'UR', 'LR', 'R')

# comments that steer a tool rather than describe the code
DIRECTIVE_COMMENT = re.compile(r'^\s*(NOLINT|clang-format (on|off))\b')

# a capitalized ordinary word, acronyms, constants and type names stay allowed
CAPITALIZED_WORD = re.compile(r'^[A-Z][a-z]+([\s,.;:]|$)')

# two sentences on one line
TWO_SENTENCES = re.compile(r'[a-z0-9)\]"]\.\s+[A-Z]')

# lines a comment line may follow inside a body: an opening brace, a label or a preprocessor line
OPENING_LINE = re.compile(r'(\{|^\s*(public|protected|private)\s*:|^\s*(case\b.*|default\s*):|^\s*#.*)$')

# sources of one system only
PLATFORM_SOURCES = r'/src/(posix|windows)/'

# idioms: rule, message, pattern, scope, view, lines that may hold it, paths that may hold it
# the scopes are all, headers, sources, tests and programs (sources outside tests), the views are code (comments and
# texts blanked) and line (the line as it is)
IDIOMS = (
    ('C-208', '#ifdef or #if !defined', r'^\s*#\s*(ifdef|if\s*!\s*defined)', 'all', 'line', None, None),
    ('C-208', '#ifndef outside the guard', r'^\s*#\s*ifndef ', 'all', 'line', r'_H$', None),
    ('C-211', 'using-declaration', r'^\s*using \w+(::\w+)+;', 'all', 'code', None, None),
    ('C-211', 'using namespace std outside a function', r'^using\s+namespace\s+(::)?std\s*;', 'all', 'code', None, None),
    ('C-212', 'class or struct in a source file', r'^\s*(class|struct) \w+( final)?( :.*)?$', 'programs', 'code', None,
     None),
    ('C-213', 'char **argv', r'char \*\*argv', 'all', 'code', None, None),
    ('C-214', 'code for one system', r'\b(_WIN32|_WIN64|__linux__|__unix__|__APPLE__|__MINGW32__)\b', 'all', 'code',
     None, PLATFORM_SOURCES),
    ('C-302', 'template', r'^\s*template\s*<', 'all', 'code', None, None),
    ('C-302', 'typedef', r'\btypedef\b', 'all', 'code', None, None),
    ('C-302', 'constexpr function', r'^\s*(\[\[nodiscard\]\] )?(static )?(inline )?constexpr [\w:<>, ]+ \w+\(', 'all',
     'code', None, None),
    ('C-303', '[[nodiscard]] on a void function', r'\[\[nodiscard\]\] (virtual |static )?void\b(?! \*)', 'all', 'code',
     None, None),
    ('C-304', 'const_cast or std::move', r'\bconst_cast\b|\bstd::move\(', 'all', 'code', None, None),
    ('C-305', 'const pointer', r'\* ?const \w', 'all', 'code', None, None),
    ('C-306', 'pointer for a second result', r'\*\w+ = nullptr\)', 'headers', 'code', None, None),
    ('C-307', 'empty {} as an argument', r'[(,] ?\{\}\)', 'all', 'code', None, None),
    ('C-307', 'empty {} as a first value', r'^\s+[\w:<>, ]+ [a-z]\w*\{\};', 'all', 'code', None, None),
    ('C-402', 'reference member without a reference comment', r'^\s+(const )?[\w:<>]+ &\w+;(?!\s*// reference)',
     'headers', 'line', None, None),
    ('C-403', 'mutable member that is not a mutex', r'\bmutable\b', 'all', 'code', r'mutable std::\w*mutex', None),
    ('C-404', 'override instead of final', r'\boverride\b', 'all', 'code', r'^\s+~\w+\(\) override;$', None),
    ('C-405', 'make_unique, make_shared or reset()', r'make_unique|make_shared|\.reset\(\)', 'all', 'code', None, None),
    ('C-505', 'warning switched off in a comment', r'NOLINTNEXTLINE|NOLINTBEGIN|NOLINT\(|cppcheck-suppress', 'all',
     'line', None, None),
    ('C-601', 'U after a number', r'(?<![\w.])[0-9]+[uU]\b', 'all', 'code', None, None),
    ('C-601', 'lower-case hex digit', r'\b0x[0-9A-Fa-f]*[a-f]', 'all', 'code', None, None),
    ('C-601', 'separator in a number', r"[0-9]'[0-9]", 'all', 'code', None, None),
    ('C-602', 'cast to void', r'static_cast<void>|\(void\)\s*\w', 'all', 'code', None, None),
    ('C-603', 'index++ or index += 1', r'[\w\])](\+\+|--)[;),]|[+-]= 1;', 'all', 'code', None, None),
    ('C-604', 'size compared with zero', r'\.size\(\) (==|!=|>) 0\b', 'all', 'code', None, None),
    ('C-605', 'C array', r'\b(char|u?int[0-9]*(_t)?|float|double|bool) \w+\[\w+\]', 'all', 'code', None, None),
    ('C-701', 'range-based for', r'\bfor \([^;]*[^:]:[^:][^;]*\)', 'all', 'code', None, None),
    ('C-702', 'lambda that captures everything', r'\[(=|&)\]|\[(=|&),', 'all', 'code', None, None),
    ('C-703', 'own minimum or maximum', r'(\w+) [<>]=? (\w+) \? (\1 : \2|\2 : \1)', 'all', 'code', None, None),
    ('C-704', 'auto outside a lambda', r'\bauto\b', 'all', 'code', r'auto \w+ =( \[|$)', None),
    ('C-705', 'search result checked with ?:', r'[=!]= [^;]*c?end\(\)\)? \?', 'all', 'code', None, None),
    ('C-801', 'abbreviated name', r'(?<![.>])\b(msg|buf|len|idx|cnt|ptr|tmp)([A-Z]\w*)?\b|[a-z](Msg|Buf|Len|Idx|Cnt|Ptr|Tmp)\b',
     'all', 'code', None, None),
    ('C-802', 'MAX or MIN in a name', r'\b(MAX|MIN)_|\b(max|min)[A-Z]', 'all', 'code', None, None),
    ('C-803', 'unit in a name', r'\b[a-z]\w*(Ms|Msec|Millis)\b(?!\()|\b[A-Z][A-Z0-9_]*_MS\b', 'all', 'code', None,
     None),
    ('C-803', 'time as a number', r'\b(int|u?int[0-9]+_t|size_t|double|float) \w*(TIMEOUT|PERIOD|DELAY|Timeout)\b',
     'all', 'code', None, None),
    ('C-804', 'question to an object with is, has or can', r'\bbool (is|has|can)[A-Z]\w*\([^)]*\) const', 'all', 'code',
     None, None),
    ('C-805', 'lookup with find or By', r'(?<!std::)\bfind[A-Z]\w*\(|\b[a-z]\w*By[A-Z]\w*\(', 'all', 'code', None, None),
    ('C-806', 'unsigned, long or short', r'\b(unsigned|long|short)\b', 'all', 'code', None, None),
    ('C-807', 'name with the letter A or B', r'\b[a-z][a-zA-Z]*[a-z][AB]\b', 'all', 'code', None, None),
    ('C-901', 'static constexpr in a header', r'^\s*static constexpr', 'headers', 'code', None, None),
    ('C-902', 'constant outside a function', r'^(static )?(constexpr|const) [^(]*(=|;$)', 'sources', 'code', None, None),
    ('C-903', 'enum without class, type or the ending Type', r'\benum\b', 'all', 'code', r'enum class \w+Type : u?int\d+_t',
     None),
    ('C-904', 'exception', r'\bthrow\b|\btry\b|\bcatch \(', 'all', 'code', None, None),
    ('C-905', 'printf', r'\b[fsv]?n?printf\(|\bputs\(', 'all', 'code', None, None),
    ('C-906', 'random numbers without a fixed seed', r'random_device|\bs?rand\(', 'all', 'code', None, None),
    ('T-101', 'Catch2 header other than catch_all.hpp', r'#include <catch2/', 'tests', 'line', r'catch_all\.hpp', None),
    ('T-102', 'test without a fixture', r'^(TEST_CASE|SCENARIO)\(', 'tests', 'code', None, None),
    ('T-103', 'test name in lower case', r'TEST_CASE(_METHOD)?\([^"]*"[a-z]|^\s+"[a-z][^"]*",$', 'tests', 'line', None,
     None),
    ('T-103', 'test name with a full stop', r'TEST_CASE(_METHOD)?\([^"]*"[^"]*\.",|^\s+"[A-Z][^"]*\.",$', 'tests', 'line',
     None, None),
    ('T-103', 'tags that are not [Class][subject]', r'"\[[^"]*\]"\)', 'tests', 'line',
     r'"\[[A-Z]\w*\]\[[a-z]\w*\]"\)', None),
    ('T-104', 'assertion other than REQUIRE and REQUIRE_FALSE', r'\b(CHECK\w*|REQUIRE_(?!FALSE\b)\w+)\(', 'tests', 'code',
     None, None),
    ('T-104', 'REQUIRE with ! or !=', r'REQUIRE\((!|[^;]*!=)', 'tests', 'code', None, None),
    ('T-105', 'GENERATE', r'\bGENERATE\w*\(', 'tests', 'code', None, None),
    ('T-106', 'size compared with a plain number', r'\.size\(\) == [0-9]+\)', 'tests', 'code', None, None),
    ('T-108', 'sleep in a test', r'\b(sleep_for|sleep_until|sleep|usleep)\(', 'tests', 'code', None, None),
)

# rules that the functions below check
FUNCTION_RULES = ('C-101', 'C-102', 'C-201', 'C-202', 'C-203', 'C-204', 'C-205', 'C-207', 'C-209', 'C-210', 'C-401', 'C-402',
                  'C-501', 'C-502', 'C-503', 'C-504', 'T-107')

RULES = FUNCTION_RULES + tuple(sorted(set(idiom[0] for idiom in IDIOMS) - set(FUNCTION_RULES)))

# opening line of a class or struct
RECORD_OPENING = re.compile(r'^(class|struct) \w+')

# data member with a first value in the class
MEMBER_INITIALIZER = re.compile(r'^\s+(?=\S)(?!(using|static|friend)\b)[^()=]*[\w>\]](\{[^{}()]*\}| = [^;]*);\s*$')

# data member on one line
MEMBER = re.compile(r'^    (?!(using|static|friend|return|public|private|protected)\b)[\w:<>,&* ]+[ &*]\w+;')


class Comment:
    """One comment of a source with its position."""

    def __init__(self, kind, start, end, text):
        self.kind = kind
        self.start = start
        self.end = end
        self.text = text
        self.first_line = 0
        self.last_line = 0
        self.alone = False


def blank(characters, start, end):
    """Replace the characters of a range by spaces, line ends stay."""
    for index in range(start, end):
        if characters[index] != '\n':
            characters[index] = ' '


def find_quoted_end(text, index, quote):
    """Return the index after the closing quote of a literal that starts at index."""
    position = index + 1
    while position < len(text):
        character = text[position]
        if character == '\\':
            position += 2
            continue
        if character == quote:
            return position + 1
        if character == '\n':
            return position
        position += 1
    return len(text)


def find_string_end(text, index):
    """Return the index after a string literal that starts with the quote at index."""
    for prefix in RAW_STRING_PREFIXES:
        start = index - len(prefix)
        if start < 0 or text[start:index] != prefix:
            continue
        if start > 0 and text[start - 1] in IDENTIFIER_CHARACTERS:
            continue
        opening = text.find('(', index)
        closing = ')' + text[index + 1:opening] + '"'
        end = text.find(closing, opening)
        return len(text) if opening < 0 or end < 0 else end + len(closing)
    return find_quoted_end(text, index, '"')


def scan_source(text):
    """Return the code view of a source, with comments and literal contents blanked, and its comments."""
    characters = list(text)
    comments = []
    index = 0
    while index < len(text):
        # line comment
        if text.startswith('//', index):
            end = text.find('\n', index)
            end = len(text) if end < 0 else end
            comments.append(Comment('line', index, end, text[index + 2:end]))
            blank(characters, index, end)
            index = end
            continue

        # block comment
        if text.startswith('/*', index):
            end = text.find('*/', index + 2)
            end = len(text) if end < 0 else end + 2
            comments.append(Comment('block', index, end, text[index:end]))
            blank(characters, index, end)
            index = end
            continue

        # string and character literals, a quote after a digit separates digits
        character = text[index]
        if character == '"':
            end = find_string_end(text, index)
            blank(characters, index + 1, end - 1)
            index = end
            continue
        if character == '\'' and (index == 0 or text[index - 1] not in IDENTIFIER_CHARACTERS):
            end = find_quoted_end(text, index, '\'')
            blank(characters, index + 1, end - 1)
            index = end
            continue
        index += 1
    return ''.join(characters), comments


class Source:
    """One C++ source with its lines, its code view and its comments."""

    def __init__(self, path, relative_path):
        with open(path, encoding='utf-8', errors='replace', newline='') as source:
            original_text = source.read()
        self.carriage_return_lines = [number for number, line in enumerate(original_text.split('\n'), 1)
                                      if '\r' in line]
        self.text = original_text.replace('\r\n', '\n')
        self.relative_path = relative_path
        self.lines = self.text.split('\n')
        code, self.comments = scan_source(self.text)
        self.code_lines = code.split('\n')
        line_starts = [0] + [match.end() for match in re.finditer('\n', self.text)]
        for comment in self.comments:
            comment.first_line = bisect.bisect_right(line_starts, comment.start)
            comment.last_line = bisect.bisect_right(line_starts, max(comment.start, comment.end - 1))
            comment.alone = self.code_lines[comment.first_line - 1].strip() == ''

    def get_line(self, number):
        """Return a line by its number, an empty text outside the file."""
        if number < 1 or number > len(self.lines):
            return ''
        return self.lines[number - 1]

    def get_code_line(self, number):
        """Return the code view of a line by its number, an empty text outside the file."""
        if number < 1 or number > len(self.code_lines):
            return ''
        return self.code_lines[number - 1]


def find_formatter():
    """Return the clang-format 18 of this computer, None without one."""
    for name in (os.environ.get('CLANG_FORMAT'), 'clang-format-18', 'clang-format'):
        path = shutil.which(name) if name else None
        if path is None:
            continue
        version = subprocess.run([path, '--version'], stdout=subprocess.PIPE, universal_newlines=True, check=False).stdout
        if re.search(r'version 18\.', version):
            return path
    return None


def split_project(path):
    """Return the name of the project without its number, and the path inside the project."""
    parts = path.split('/')
    return re.sub(r'^[0-9]+_', '', parts[1]) if len(parts) > 2 else '', '/'.join(parts[2:])


def get_upper_snake(name):
    """Return a PascalCase name in UPPER_SNAKE."""
    return re.sub(r'(?<=[a-z0-9])(?=[A-Z])|(?<=[A-Z])(?=[A-Z][a-z])', '_', name).upper()


def is_in_scope(path, scope):
    """Tell whether an idiom concerns a file."""
    is_test = '/tests/' in path
    return {'all': True, 'headers': path.endswith('.h'), 'sources': path.endswith('.cpp'),
            'tests': is_test and path.endswith('.cpp'), 'programs': path.endswith('.cpp') and not is_test}[scope]


def check_layout(root, path, formatter, fix, add):
    """Compare a file with the output of the formatter, or repair it."""
    full_path = os.path.join(root, path)
    command = [formatter, '--style=file:%s' % os.path.join(root, '.clang-format'), full_path]
    if fix:
        subprocess.run(command[:2] + ['-i', full_path], check=True)
        with open(full_path, 'rb') as file:
            data = file.read()
        repaired = data.replace(b'\r\n', b'\n').rstrip(b'\n') + b'\n'
        if repaired != data:
            with open(full_path, 'wb') as file:
                file.write(repaired)
        return
    output = subprocess.run(command, stdout=subprocess.PIPE, check=True).stdout.decode('utf-8', 'replace')
    with open(full_path, encoding='utf-8', errors='replace', newline='') as file:
        lines = file.read().split('\n')
    changes = difflib.SequenceMatcher(None, lines, output.split('\n'), autojunk=False).get_opcodes()
    for kind, first, last, _, _ in changes:
        if kind != 'equal':
            add(first + 1, 'C-101', 'layout differs from the formatter in %d lines' % max(1, last - first))


def check_file(source, add):
    """Check the rules about names, guard, namespace and the first lines of a file."""
    project, inner = split_project(source.relative_path)
    folder, name = os.path.split(inner)
    stem = os.path.splitext(name)[0]
    is_header = name.endswith('.h')
    is_library = folder.split('/')[0] in ('include', 'src') and stem != 'main'
    if source.carriage_return_lines:
        add(source.carriage_return_lines[0], 'C-102', 'line ends with CR LF')
    if not source.text.endswith('\n'):
        add(len(source.lines), 'C-102', 'the last line has no end')
    if source.get_line(1).lstrip().startswith(('//', '/*')):
        add(1, 'C-209', 'file starts with a comment')

    # names of files
    if is_library or is_header:
        if not re.match(r'^[A-Z][A-Za-z0-9]*$', stem):
            add(1, 'C-203', 'file name is not in PascalCase')
    elif folder.split('/')[0] == 'tests':
        if not re.match(r'^test_[A-Z][A-Za-z0-9]*$', stem):
            add(1, 'C-203', 'test file is not named test_Name.cpp')
    elif not re.match(r'^[a-z][a-z0-9_]*$', stem):
        add(1, 'C-203', 'program file name is not in lower case')

    # guard, own header and namespace
    if is_header:
        guard = '%s_%s_H' % (project.upper(), get_upper_snake(stem))
        last_lines = [line for line in source.lines if line.strip()][-1:]
        if source.lines[:2] != ['#ifndef ' + guard, '#define ' + guard] or last_lines != ['#endif // ' + guard]:
            add(1, 'C-204', 'the include guard is not %s' % guard)
    elif is_library:
        first_line = source.get_line(1)
        if not re.match(r'^#include "[^"]*include/%s\.h"$' % re.escape(stem), first_line) or source.get_line(2) != '':
            add(1, 'C-205', 'the file does not start with its own header and a blank line')
    if is_library:
        namespace = 'namespace %s::%s {' % (project, stem)
        if namespace not in source.lines:
            add(1, 'C-210', 'the file has no "%s"' % namespace)


def check_includes(root, source, add):
    """Check that an own header is found from the folder of the file that includes it, in the same project."""
    folder = os.path.dirname(os.path.join(root, source.relative_path))
    project = os.path.join(root, *source.relative_path.split('/')[:2], '')
    for number, line in enumerate(source.lines, 1):
        match = re.match(r'^\s*#\s*include "([^"]+)"', line)
        if match and not os.path.isfile(os.path.join(folder, match.group(1))):
            add(number, 'C-207', 'own header without its relative path')
        elif match and not os.path.normpath(os.path.join(folder, match.group(1))).startswith(project):
            add(number, 'C-201', 'header of another project')


def check_declarations(source, add):
    """Check the functions of a header and the first value of every enum."""
    for number, line in enumerate(source.code_lines, 1):
        if (source.relative_path.endswith('.h') and RESULT_FUNCTION.match(line)
                and not re.search(r'^\s*(virtual |static )*void \w|\b(from|to)[A-Z]\w*Type\(', line)
                and not source.get_code_line(number - 1).rstrip().endswith('[[nodiscard]]')):
            add(number, 'C-303', 'function with a result without [[nodiscard]]')
        if re.match(r'^\s*enum class [^;]*$', line) and '{' in line:
            values = ' '.join([line] + source.code_lines[number:]).split('{', 1)[1]
            if not re.match(r'\s*UNKNOWN = 0\b', values):
                add(number, 'C-903', 'the first value is not UNKNOWN = 0')


def check_line_comments(source, add):
    """Check the // comments."""
    alone_lines = set()
    for comment in source.comments:
        if comment.kind != 'line' or DIRECTIVE_COMMENT.match(comment.text):
            continue
        text = comment.text.strip()
        if comment.alone:
            alone_lines.add(comment.first_line)
        if re.search(r'[.;:]$', text) and 'http' not in text:
            add(comment.first_line, 'C-502', 'comment ends with punctuation')
        if CAPITALIZED_WORD.match(text) or CAPITALIZED_WORD.match(re.sub(r'^NOTE: ', '', text)):
            add(comment.first_line, 'C-502', 'comment starts with a capital letter')

    # one line, after a blank line or an opening line, directly above its code
    for number in sorted(alone_lines):
        if number - 1 in alone_lines:
            add(number, 'C-502', 'comment has more than one line')
            continue
        previous_line = source.get_code_line(number - 1).rstrip()
        if number > 1 and previous_line.strip() != '' and not OPENING_LINE.search(previous_line):
            add(number, 'C-503', 'comment follows code without a blank line')
        if source.get_line(number + 1).strip() == '':
            add(number, 'C-503', 'comment is followed by a blank line')


def check_block_comments(source, add):
    """Check the block comments."""
    for comment in source.comments:
        if comment.kind != 'block':
            continue
        if comment.first_line == comment.last_line:
            add(comment.first_line, 'C-501', 'block comment on one line')
            continue
        if not comment.alone or source.get_line(comment.first_line).strip() != '/*':
            add(comment.first_line, 'C-501', '/* is not alone on its line')
        if source.get_line(comment.last_line).strip() != '*/':
            add(comment.last_line, 'C-501', '*/ is not alone on its line')
        for number in range(comment.first_line + 1, comment.last_line):
            match = re.match(r'^\s*\* ([^\s@\\|#=*-].*)$', source.get_line(number))
            if match is None:
                add(number, 'C-501', 'line is not " * " and a sentence')
            elif not re.search(r'[.!?:]$', match.group(1).rstrip()):
                add(number, 'C-501', 'sentence without a full stop')
            elif TWO_SENTENCES.search(match.group(1)):
                add(number, 'C-501', 'two sentences on one line')


def check_members(source, add):
    """Check the data members of classes and structs."""
    kind, depth = None, 0
    for number, line in enumerate(source.code_lines, 1):
        opening = RECORD_OPENING.match(line)
        if kind is None:
            if opening is not None and not line.rstrip().endswith(';'):
                kind, depth = opening.group(1), line.count('{')
            continue
        if line.startswith('};'):
            kind = None
            continue
        if depth == 1:
            if kind == 'class' and MEMBER_INITIALIZER.match(line) and line.count('(') == line.count(')'):
                add(number, 'C-401', 'member gets its first value in the class')
            if MEMBER.match(line) and '//' not in source.get_line(number):
                add(number, 'C-402', 'member without a comment')
        depth += line.count('{') - line.count('}')


def check_test_bodies(source, add):
    """Check that the bodies of tests use the fixture without this->."""
    if not is_in_scope(source.relative_path, 'tests'):
        return
    inside = False
    for number, line in enumerate(source.code_lines, 1):
        if line.startswith('TEST_CASE_METHOD('):
            inside = True
        elif line.startswith('}'):
            inside = False
        elif inside and 'this->' in line:
            add(number, 'T-107', 'this-> in the body of a test')


def check_idioms(source, add):
    """Check the idioms of the table."""
    for rule, message, pattern, scope, view, allowed_lines, allowed_paths in IDIOMS:
        if not is_in_scope(source.relative_path, scope):
            continue
        if allowed_paths is not None and re.search(allowed_paths, source.relative_path):
            continue
        for number, line in enumerate(source.code_lines if view == 'code' else source.lines, 1):
            if re.search(pattern, line) and not (allowed_lines is not None and re.search(allowed_lines, line)):
                add(number, rule, message)


def check(root, path, formatter, fix):
    """Check one C++ file, return the findings as (path, line, rule, message)."""
    findings = []

    def add(number, rule, message):
        findings.append((path, number, rule, message))

    check_layout(root, path, formatter, fix, add)
    source = Source(os.path.join(root, path), path)
    check_file(source, add)
    check_includes(root, source, add)
    check_declarations(source, add)
    check_line_comments(source, add)
    check_block_comments(source, add)
    check_members(source, add)
    check_test_bodies(source, add)
    check_idioms(source, add)
    for comment in source.comments:
        if re.search(r'\b(TODO|FIXME)\b', comment.text):
            add(comment.first_line, 'C-504', 'TODO or FIXME')
    return findings


def check_projects(root, folders, checked):
    """Check the folders of the projects, return the findings as (path, line, rule, message).

    A file with another ending that is among the checked ones has been checked in its own way."""
    findings = []
    for folder in folders:
        pattern = r'^[0-9]{2,3}_[a-z][a-z0-9_]*$' if folder == 'examples' else r'^[a-z][a-z0-9_]*$'
        base = os.path.join(root, folder)
        for name in sorted(os.listdir(base)) if os.path.isdir(base) else ():
            path = '%s/%s' % (folder, name)
            if name == 'README.md':
                continue
            if not os.path.isdir(os.path.join(base, name)):
                findings.append((path, 0, 'C-201', 'file outside the folder of a project'))
                continue
            if not re.match(pattern, name):
                findings.append((path, 0, 'C-201', 'folder name is not %s' % (
                    'NN_name in lower case' if folder == 'examples' else 'in lower case')))
            if not os.path.isfile(os.path.join(base, name, 'CMakeLists.txt')):
                findings.append((path, 0, 'C-201', 'project without CMakeLists.txt'))

            # a file with another ending is not checked, so it is not allowed
            for parent, _, names in os.walk(os.path.join(base, name)):
                for file in sorted(names):
                    relative = os.path.relpath(os.path.join(parent, file), root).replace(os.sep, '/')
                    if file.endswith(FOREIGN_ENDINGS) and relative not in checked:
                        findings.append((relative, 1, 'C-203', 'a C++ file ends in .h or .cpp'))

            # every header has its source, for a system of its own also below src/
            headers = os.path.join(base, name, 'include')
            sources = [source for _, _, names in os.walk(os.path.join(base, name, 'src')) for source in names]
            for header in sorted(os.listdir(headers)) if os.path.isdir(headers) else ():
                if header.endswith('.h') and header[:-2] + '.cpp' not in sources:
                    findings.append(('%s/include/%s' % (path, header), 1, 'C-202', 'header without its source file'))
    return findings
