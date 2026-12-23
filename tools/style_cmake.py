"""Format the CMake files and check them against the rules of docs/STYLE-CMAKE.md, used by check_style.py."""

import difflib
import os
import re

RULES = ('M-101', 'M-102', 'M-103', 'M-104', 'M-105', 'M-201', 'M-202', 'M-203', 'M-204', 'M-205', 'M-206', 'M-301', 'M-302',
         'M-303', 'M-304', 'M-305', 'M-306', 'M-308', 'M-401', 'M-402', 'M-403')

# commands that open and close a block, and the ones that do both
OPENING = ('if', 'foreach', 'while', 'function', 'macro', 'block')
CLOSING = ('endif', 'endforeach', 'endwhile', 'endfunction', 'endmacro', 'endblock')
MIDDLE = ('else', 'elseif')

# commands with a blank before the bracket
SPACED = ('if', 'elseif', 'foreach', 'while')

# commands that change a whole folder
FOLDER_COMMANDS = ('include_directories', 'link_libraries', 'link_directories', 'add_definitions', 'add_compile_options',
                   'add_compile_definitions', 'add_link_options')

KEYWORDS = ('PUBLIC', 'PRIVATE', 'INTERFACE')

# words behind the name of a target that are no files
TARGET_WORDS = KEYWORDS + ('STATIC', 'SHARED', 'MODULE', 'OBJECT', 'ALIAS', 'IMPORTED', 'GLOBAL', 'EXCLUDE_FROM_ALL', 'WIN32')

# the one comment in capitals, it stands above the part that nobody edits
BANNER = 'DO NOT EDIT BELOW'

# main file of the tests of a case study
TEST_MAIN = 'tests/test_main.cpp'

# the three lines that set the language
LANGUAGE = (('CMAKE_CXX_STANDARD', '17'), ('CMAKE_CXX_STANDARD_REQUIRED', 'ON'), ('CMAKE_CXX_EXTENSIONS', 'OFF'))

# one piece of a CMake file: comment, bracket argument, quoted argument, bracket, line end, blanks or a word
PIECE = re.compile(r'#\[(?P<c>=*)\[.*?\](?P=c)\]|#[^\n]*|\[(?P<b>=*)\[.*?\](?P=b)\]|"(?:\\.|[^"\\])*"|[()]|\n|[ \t]+|'
                   r'(?:\\.|\$\{[^}\n]*\}|[^\s()"#\\]|\\$)+|.', re.DOTALL)


class Command:
    """One command with its line and its arguments, each argument with its own line."""

    def __init__(self, name, line):
        self.name = name
        self.line = line
        self.last_line = line
        self.arguments = []

    def get_words(self):
        """Return the arguments without their lines and quotes."""
        return [text.strip('"') for text, _ in self.arguments]


def read_commands(text):
    """Return the commands of a CMake file and, for every line, how it starts.

    The start of a line is (depth of the open brackets, True inside a text or comment of more than one line).
    """
    commands, starts = [], [(0, False)]
    line, depth, name, command = 1, 0, None, None
    for match in PIECE.finditer(text):
        piece = match.group(0)
        if piece == '\n':
            line += 1
            starts.append((depth, False))
        elif piece == '(':
            if depth == 0 and name is not None:
                command = Command(name[0].lower(), name[1])
                commands.append(command)
            elif command is not None:
                command.arguments.append((piece, line))
            depth += 1
        elif piece == ')':
            depth = max(0, depth - 1)
            if depth == 0 and command is not None:
                command.last_line = line
                command = None
            elif command is not None:
                command.arguments.append((piece, line))
        elif not piece.strip():
            continue
        else:
            if not piece.startswith('#'):
                if depth == 0:
                    name = (piece, line)
                elif command is not None:
                    command.arguments.append((piece, line))
            starts += [(depth, True)] * piece.count('\n')
            line += piece.count('\n')
    return commands, starts


def clear_condition(content):
    """Return an else or endif line without the condition between its brackets."""
    depth = 0
    for index, character in enumerate(content):
        depth += {'(': 1, ')': -1}.get(character, 0)
        if character == ')' and depth == 0:
            return content[:content.index('(')] + '()' + content[index + 1:]
    return content


def format_text(text):
    """Return a CMake file in the layout of the style."""
    text = text.replace('\r\n', '\n')
    _, starts = read_commands(text)
    output, level, shift, command_indent = [], 0, 0, 0
    for line, (depth, is_inside), (_, is_open) in zip(text.split('\n'), starts, starts[1:] + [(0, False)]):
        if is_inside:
            output.append(line)
            continue

        # the blanks inside a text belong to it
        content = line.lstrip() if is_open else line.strip()
        if '"' not in content and not is_open:
            content = content.replace('\t', '    ')
        if content == '':
            if output and output[-1] != '':
                output.append('')
            continue
        indent = len(line.expandtabs(4)) - len(line.expandtabs(4).lstrip())
        if depth == 0:
            match = re.match(r'^(\w+)\s*\(\s*(.*)$', content, re.DOTALL)
            if match:
                name = match.group(1).lower()
                if name in CLOSING + MIDDLE:
                    level = max(0, level - 1)
                command_indent = 4 * level
                shift = command_indent - indent
                content = name + (' (' if name in SPACED else '(') + match.group(2)
                if name in CLOSING + ('else',):
                    content = clear_condition(content)
                if name in OPENING + MIDDLE:
                    level += 1
            output.append(' ' * (4 * level if not match else command_indent) + content)
        elif content.startswith(')'):
            output.append(' ' * (command_indent + 4 * (depth - 1)) + content)
        else:
            output.append(' ' * max(command_indent + 4, indent + shift) + content)

    # the last line ends
    while output and output[-1] == '':
        output.pop()
    return '\n'.join(output) + '\n'


def check_layout(text, add):
    """Compare a file with the output of the formatter."""
    if '\r' in text:
        add(text[:text.index('\r')].count('\n') + 1, 'M-102', 'line ends with CR LF')
        text = text.replace('\r\n', '\n')
    if not text.endswith('\n'):
        add(text.count('\n') + 1, 'M-102', 'the last line has no end')
        text += '\n'
    lines = text.split('\n')
    changes = difflib.SequenceMatcher(None, lines, format_text(text).split('\n'), autojunk=False).get_opcodes()
    for kind, first, last, _, _ in changes:
        if kind != 'equal':
            add(first + 1, 'M-101', 'layout differs from the formatter in %d lines' % max(1, last - first))


def check_comments(text, add):
    """Check the comment line of every block."""
    _, starts = read_commands(text)
    lines = text.split('\n')
    for number, line in enumerate(lines, 1):
        content = line.strip()
        previous = lines[number - 2].strip() if number > 1 else ''
        if starts[number - 1][1] or content == '':
            continue
        if not content.startswith('#'):
            if previous == '' and starts[number - 1][0] == 0:
                add(number, 'M-103', 'block without a comment line')
            continue
        words = content.strip('#').strip()
        if previous.startswith('#'):
            add(number, 'M-103', 'comment has more than one line')
        if re.match(r'^[A-Z][a-z]+\b', words):
            add(number, 'M-103', 'comment starts with a capital letter')
        if words == '':
            add(number, 'M-103', 'comment without a word')
        elif re.match(r'^[A-Z]{5,}\b', words) and words != BANNER:
            add(number, 'M-103', 'comment in capitals')
        if words.endswith('.'):
            add(number, 'M-103', 'comment ends with a full stop')


def check_project(commands, path, add):
    """Check the start of the CMakeLists.txt in the folder of a project."""
    names = [command.name for command in commands]
    first = commands[0] if commands else Command('', 1)
    if first.name != 'cmake_minimum_required' or first.get_words()[:2] != ['VERSION', '3.16']:
        add(first.line, 'M-201', 'the first command is not cmake_minimum_required(VERSION 3.16)')
    if 'project' not in names:
        add(1, 'M-201', 'there is no project()')
        return
    project = commands[names.index('project')]
    if not re.match(r'^[a-z][a-z0-9_]*$', (project.get_words() + [''])[0]):
        add(project.line, 'M-202', 'the name of the project is not in lower case with _ between its words')

    # language of a project with C++ files
    words = project.get_words()
    if 'LANGUAGES' not in words:
        add(project.line, 'M-202', 'project() does not name its language')
    if 'NONE' in words or ('LANGUAGES' in words and 'CXX' not in words):
        return
    settings = [tuple(command.get_words()[:2]) for command in commands if command.name == 'set']
    for setting in LANGUAGE:
        if setting not in settings:
            add(project.line, 'M-203', 'set(%s %s) is missing' % setting)


def check_order(root, folder, commands, add):
    """Check the order of the targets, and that the files of a library stand from the bottom to the top."""
    kinds = {'add_library': 0, 'add_executable': 1, 'enable_testing': 2}
    highest = 0
    for command in commands:
        kind = kinds.get(command.name)
        if kind is None or highest == 2:
            continue
        if kind < highest:
            add(command.line, 'M-105', 'the order of the targets is library, programs, tests')
        highest = max(highest, kind)

    # a file stands below the ones that it includes
    for command in commands:
        if command.name != 'add_library':
            continue
        names = [re.sub(r'^include/|\.h$', '', word) for word, _ in command.arguments if re.match(r'^include/.*\.h$', word)]
        lines = {re.sub(r'^include/|\.h$', '', word): line for word, line in command.arguments}
        included = {}
        for name in names:
            included[name] = set()
            for path in ('include/%s.h' % name, 'src/%s.cpp' % name):
                if os.path.isfile(os.path.join(root, folder, path)):
                    with open(os.path.join(root, folder, path), encoding='utf-8', errors='replace') as file:
                        found = re.findall(r'(?m)^#include "([^"]+)\.h"', file.read())
                    included[name] |= {path.split('/')[-1] for path in found}
        for index, name in enumerate(names):
            later = [other for other in names[index + 1:] if other in included[name] and name not in included[other]]
            if later:
                add(lines[name], 'M-105', '%s uses %s, so it stands below it' % (name, later[0]))


def check_tests(root, folder, commands, add):
    """Check that every test of a project is built and run."""
    tests = os.path.join(root, folder, 'tests')
    names = sorted(name for name in os.listdir(tests) if name.endswith('.cpp')) if os.path.isdir(tests) else []
    words = [word for command in commands for word in command.get_words()]
    for name in names:
        if not any(word.endswith('tests/' + name) for word in words):
            add(1, 'M-403', 'tests/%s is in no test program' % name)
    runs = [command for command in commands if command.name == 'add_test']
    if names and not runs:
        add(1, 'M-403', 'there is no add_test')
    if len(runs) > 1:
        add(runs[1].line, 'M-403', 'more than one add_test')
    first = next((word for word in words if word.startswith('tests/')), '')
    if names and folder.startswith('case-studies/') and first != TEST_MAIN:
        add(1, 'M-403', '%s is not the first file of the tests' % TEST_MAIN)


def check_paths(command, path, add):
    """Check that a project takes no file of another project."""
    parts = path.split('/')
    for word, line in command.arguments:
        word = re.sub(r'^\$\{(CMAKE_CURRENT_SOURCE_DIR|CMAKE_CURRENT_LIST_DIR)\}/', '', word.strip('"'))
        target = os.path.normpath(os.path.join(os.path.dirname(path), word)).split(os.sep)
        if '..' in word and target[0] in ('lectures', 'case-studies') and target[:2] != parts[:2]:
            add(line, 'C-201', 'path into another project')


def check_files(command, add):
    """Check the list of files of a target: one on each line, only a header stands together with its source."""
    files = [(word.strip('"'), line) for word, line in command.arguments[1:] if word not in TARGET_WORDS]
    groups = {}
    for word, line in files:
        groups.setdefault(line, []).append(word)
    pairs = [re.sub(r'^include/|\.h$', '', word) for word, _ in files if word.endswith('.h')]
    pairs = [name for name in pairs if any(word.endswith('src/%s.cpp' % name) for word, _ in files)]
    is_list = len(files) > 1 and not (len(files) == 2 and pairs and command.line == command.last_line)
    if is_list and (command.line in groups or command.last_line in groups):
        add(command.line, 'M-104', 'a list of files has one item on each line and ) alone on the last one')
    for line, words in groups.items():
        name = re.sub(r'^src/|\.cpp$', '', words[-1])
        is_pair = len(words) == 2 and words[0] in ('include/%s.h' % name, '%s.h' % name)
        if len(words) > 1 and not is_pair and line not in (command.line, command.last_line):
            add(line, 'M-104', 'more than one item on a line')
        if len(words) == 1 and words[0].endswith('.h') and re.sub(r'^include/|\.h$', '', words[0]) in pairs:
            add(line, 'M-306', 'a header and its source do not stand on one line')


def check_command(command, option_prefix, add):
    """Check one command."""
    words = command.get_words()
    first = words[0] if words else ''
    if command.name in FOLDER_COMMANDS:
        add(command.line, 'M-302', '%s() changes a whole folder' % command.name)
    if command.name == 'set' and first == 'CMAKE_BUILD_TYPE':
        add(command.line, 'M-204', 'the file sets the build type')
    if command.name in ('set', 'string', 'list') and re.search(r'\bCMAKE_C(XX)?_FLAGS', ' '.join(words)):
        add(command.line, 'M-204', 'the file sets the compiler flags of everything')
    for word, line in command.arguments:
        if re.search(r'(^|[\s":>;])-W[a-z]', word):
            add(line, 'M-205', 'warning flag in the file')
        if '-std=' in word:
            add(line, 'M-203', 'the standard as a flag')
        if re.search(r'(^|[\s":>;])-O[0-3sg]\b', word):
            add(line, 'M-204', 'optimizer flag in the file')
    if command.name == 'option' and option_prefix and not first.startswith(option_prefix + '_'):
        add(command.line, 'M-206', 'the option does not start with %s_' % option_prefix)
    if command.name == 'option' and '_BUILD_' not in first:
        add(command.line, 'M-206', 'an option is only for programs and tests, a feature is a switch: set(LET_X ON)')
    if command.name == 'set' and not re.match(r'^[A-Z][A-Z0-9]*(_[A-Z0-9]+)+$', first):
        add(command.line, 'M-206', 'the name of a value is not in UPPER_SNAKE with the name of its family')
    if command.name in ('function', 'macro') and not re.match(r'^[a-z][a-z0-9]*(_[a-z0-9]+)*$', first):
        add(command.line, 'M-308', 'the name of a function is not in snake_case')

    # targets
    if re.match(r'^(target|add)_', command.name) and command.arguments and command.arguments[0][1] != command.line:
        add(command.line, 'M-104', 'the target does not stand on the line of its command: target_compile_options(${PROJECT_NAME}_lib PRIVATE')
    if command.name in ('add_library', 'add_executable', 'add_custom_target') and not first.startswith('${PROJECT_NAME}'):
        add(command.line, 'M-301', 'the target name does not start with ${PROJECT_NAME}')
    if command.name == 'add_library' and words[1:2] and words[1] in ('STATIC', 'SHARED', 'MODULE', 'OBJECT'):
        add(command.line, 'M-305', 'the type of the library is written')
    if command.name in ('add_library', 'add_executable'):
        check_files(command, add)
    if command.name == 'target_link_libraries':
        lines = [line for word, line in command.arguments[1:] if word not in KEYWORDS]
        if not any(word in KEYWORDS for word in words):
            add(command.line, 'M-303', 'target_link_libraries without a keyword')
        if 'PUBLIC' in words:
            add(command.line, 'M-303', 'PUBLIC in target_link_libraries')
        if len(set(lines)) != len(lines) or command.line in lines or command.last_line in lines:
            add(command.line, 'M-303', 'not every library has a line of its own')
    if command.name == 'file' and first in ('GLOB', 'GLOB_RECURSE'):
        add(command.line, 'M-304', 'file(GLOB)')
    if command.name == 'set' and re.search(r'(SOURCES|SRCS|HEADERS|FILES)$', first, re.IGNORECASE):
        add(command.line, 'M-304', 'variable for a list of files')

    # dependencies and tests
    if re.match(r'^(fetchcontent|externalproject)_', command.name) or (
            command.name == 'include' and first in ('FetchContent', 'ExternalProject')):
        add(command.line, 'M-401', 'download while CMake runs')
    if command.name in ('add_subdirectory', 'find_package') and re.search(r'(^|/)Catch2$', first):
        add(command.line, 'M-402', 'Catch2 does not come from dep/Catch2.cmake')
    if command.name == 'catch_discover_tests':
        add(command.line, 'M-403', 'catch_discover_tests')


def check(root, path, fix):
    """Check one CMake file, return the findings as (path, line, rule, message)."""
    findings = []

    def add(number, rule, message):
        findings.append((path, number, rule, message))

    full_path = os.path.join(root, path)
    with open(full_path, encoding='utf-8', errors='surrogateescape', newline='') as file:
        text = file.read()
    if fix and format_text(text) != text:
        text = format_text(text)
        with open(full_path, 'w', encoding='utf-8', errors='surrogateescape', newline='') as file:
            file.write(text)
    check_layout(text, add)
    text = text.replace('\r\n', '\n')
    check_comments(text, add)
    commands, _ = read_commands(text)

    # the shared files are toolchains and helpers, only the projects follow the rules about targets
    parts = path.split('/')
    if parts[0] not in ('lectures', 'case-studies'):
        return findings
    if len(parts) == 3 and parts[2] == 'CMakeLists.txt':
        check_project(commands, path, add)
        check_order(root, '/'.join(parts[:2]), commands, add)
        check_tests(root, '/'.join(parts[:2]), commands, add)
    name = next((command.get_words()[0] for command in commands if command.name == 'project' and command.get_words()), '')
    for command in commands:
        check_paths(command, path, add)
        check_command(command, name.upper() if len(parts) > 2 else '', add)
    return findings
