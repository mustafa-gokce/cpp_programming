"""Check classes, functions and projects against docs/STYLE-CPP.md, used by check_style.py.

style_cpp.py looks at one line after the other. The rules in here need more: the parts of a class, the pair of a header and its
source, the classes of a whole project, or the lecture in which a project begins."""

import functools
import os
import re

import style_cpp

# lecture in which a case study begins, a folder of lectures/ has the number in its name
CASE_STUDIES = {'bank': 89, 'inventory': 115, 'text_game_engine': 134, 'thread_pool': 172}

# a project that is not in the list begins after every lecture
AFTER_ALL = 999

# lectures that teach what a rule asks for, a project that begins earlier may stay without it
CATCH2_LECTURE, INDEX_LECTURE, SWITCH_LECTURE, ALGORITHM_LECTURE, PROTECTED_LECTURE = 49, 55, 81, 105, 130

# most lines between the braces of a function
MAXIMUM_BODY_LINES = 40

RULES = ('C-217', 'C-301', 'C-309', 'C-404', 'C-406', 'C-407', 'C-408', 'C-409', 'C-414', 'C-514', 'C-606', 'C-610', 'C-611', 'C-613', 'C-701', 'C-706', 'C-707',
         'C-912', 'T-112', 'T-114')

# lines that forbid copy and move, always these, X stands for the name of the class
DELETED_MEMBERS = ('// delete copy constructor and copy assignment operator', 'X(const X &) = delete;', 'X &operator=(const X &) = delete;', '',
                   '// delete move constructor and move assignment operator', 'X(X &&) = delete;', 'X &operator=(X &&) = delete;')

# the same in a fixture, there they stand in one block
DELETED_IN_FIXTURE = ('// delete copy and move operators', 'X(const X &) = delete;', 'X &operator=(const X &) = delete;', 'X(X &&) = delete;',
                      'X &operator=(X &&) = delete;')

# // lines that a header may have outside of the functions of a template
HEADER_COMMENT = re.compile(r'^// (delete (copy|move)\b|forward declaration|check settings$)')

# mark in the code such as ';' that means something, a letter, a digit, a blank and a line break are no mark
MARK = re.compile(r"'([^\w\s\\'])'")

# algorithms that write into the range of their first two arguments
WRITING = re.compile(r'\bstd::(stable_)?(sort|partition|remove|remove_if|unique|reverse|rotate|shuffle|fill|generate|iota|transform|swap_ranges|'
                     r'replace|replace_if|nth_element)\(|\.(erase|insert|assign|splice)\(|::iterator\b')

# numbers, bool and characters
NUMBER = r'(?:bool|char|int|float|double|(?:std::)?(?:size_t|u?int\w*_t))'


class Item:
    """One declaration in a class."""

    def __init__(self, line, text, section, has_body):
        self.line, self.text, self.section, self.has_body = line, re.sub(r'\s+', ' ', text).strip(), section, has_body
        self.plain = strip_templates(re.sub(r'\[\[\w+\]\] ', '', self.text))
        self.kind, self.name, self.end = '', '', line

    def decide(self, record):
        """Find out what the declaration is."""
        opening = self.plain.partition('(')[0]
        if re.match(r'^(using|friend|static_assert)\b', self.plain):
            self.kind = 'other'
        elif re.match(r'^(enum|struct|class|union)\b', self.plain):
            self.kind = 'type'
        elif '~' in opening:
            self.kind, self.name = 'destructor', '~' + record
        elif re.match(r'^((explicit|inline|constexpr) )*%s\(' % record, self.plain):
            self.kind, self.name = 'constructor', record
        elif 'operator' in opening or '(' in self.plain and not re.search(r'[={]', opening):
            self.kind, self.name = 'function', re.search(r'(operator.*|\w+)$', opening.rstrip()).group(1)
        elif re.match(r'^static constexpr\b', self.plain):
            match = re.search(r'(\w+)( = |\{)', self.plain)
            self.kind, self.name = 'constant', match.group(1) if match else ''
        else:
            match = re.search(r'(\w+)(\[[^\]]*\])*( = .*|\{.*)?;$', self.plain)
            self.kind, self.name = 'member', match.group(1) if match else ''

    def is_copy_or_move(self, record):
        """Tell whether this is one of the four functions that copy or move."""
        return bool(re.search(r'(^|\s)(%s|&operator=)\((const )?%s(<\w+>)? &' % (record, record), self.text))

    def begins_object(self, record):
        """Tell whether this belongs to the first part of a class: how an object comes and goes."""
        return (self.kind in ('constructor', 'destructor') or self.is_copy_or_move(record)
                or bool(re.match(r'^static (std::optional |std::unique_ptr )?%s ' % record, self.plain)))


class Record:
    """One class or struct with its declarations."""

    def __init__(self, kind, name, head, line):
        self.kind, self.name, self.line, self.end = kind, name, line, line
        self.is_final = bool(re.match(r'^(class|struct) \w+ final\b', head))
        self.bases = re.findall(r'(?:public|protected|private) (?:\w+::)*(\w+)', head.partition(' : ')[2])
        self.is_template, self.items, self.sections = False, [], []

    def get_items(self, *kinds):
        """Return the declarations of some kinds."""
        return [item for item in self.items if item.kind in kinds]


class Definition:
    """One function with a body on the outer level."""

    def __init__(self, owner, name, line, first_line, end, head):
        self.owner, self.name, self.line, self.first_line, self.end, self.head = owner, name, line, first_line, end, head


def strip_templates(text):
    """Return a text without what stands between < and >, an operator keeps its name."""
    text = re.sub(r'operator(<<|<=|<|>>|>=|>|->)', lambda match: 'operator' + str(len(match.group(1))), text)
    while re.search(r'<[^<>]*>', text):
        text = re.sub(r'<[^<>]*>', '', text)
    return text


def read_records(source):
    """Return the classes and structs of a source with their declarations."""
    records, lines, number = [], source.code_lines, 1
    while number <= len(lines):
        match = re.match(r'^(class|struct) (\w+)\b[^;(]*$', lines[number - 1])
        head, brace = '', number
        while match and brace <= len(lines) and not re.match(r'^\{(\};)?$', lines[brace - 1].rstrip()):
            head, brace = head + ' ' + lines[brace - 1].strip(), brace + 1
        if match is None or brace > len(lines):
            number += 1
            continue
        record = Record(match.group(1), match.group(2), head.strip(), number)
        record.is_template = source.get_code_line(number - 1).startswith('template')
        if lines[brace - 1].rstrip() == '{':
            read_items(lines, brace + 1, record)
        else:
            record.end = brace
        records.append(record)
        number = record.end + 1
    return records


def read_items(lines, number, record):
    """Read the declarations of a class from the line after its brace."""
    while number <= len(lines) and not lines[number - 1].startswith('}'):
        line = lines[number - 1]
        match = re.match(r'^(public|protected|private):', line)
        if match:
            record.sections.append((match.group(1), number))
        if match or not re.match(r'^    [^\s}]', line):
            number += 1
            continue

        # up to the semicolon or to the end of the body
        first, text, has_body = number, line, False
        while number < len(lines):
            following = lines[number].rstrip()
            is_complete = text.count('(') == text.count(')') and text.count('{') == text.count('}')
            if is_complete and re.search(r'[;}]$', text.rstrip()) and not following.lstrip().startswith((',', '{')):
                has_body = text.rstrip().endswith('}')
                break
            if re.match(r'^    \{', following):
                has_body = True
                while number < len(lines) and not re.match(r'^    (\{.*)?\}', lines[number]):
                    number += 1
                number += 1
                break
            text, number = text + ' ' + following.strip(), number + 1
        item = Item(first, text, len(record.sections) - 1, has_body)
        item.end = number
        item.decide(record.name)
        record.items.append(item)
        number += 1
    record.end = number


def read_definitions(source):
    """Return the functions that a source defines on its outer level."""
    found, opened = [], None
    for number, line in enumerate(source.code_lines, 1):
        if line.rstrip() in ('{', '{}'):
            start = next((row for row in range(number - 1, 0, -1) if re.match(r'^[\w\[~]', source.get_code_line(row))), 0)
            head = ' '.join(source.get_code_line(row).strip() for row in range(start, number))
            opened = None if re.match(r'^(class|struct|enum|union|namespace|TEST_CASE\w*|SCENARIO)\b', head) else (start, head)
            if line.rstrip() == '{':
                first = number + 1
                continue
            first = number
        elif not line.startswith('}'):
            continue
        if opened:
            start, head = opened
            match = re.search(r'(?:(\w+)::)?(~?\w+|operator\W+)\(', strip_templates(re.sub(r'\[\[\w+\]\] ', '', head)))
            if match:
                found.append(Definition(match.group(1) or '', match.group(2), start, first, number, head))
        opened = None
    return found


@functools.lru_cache(maxsize=None)
def read_source(root, path):
    """Return a source of the repository, it is read only once."""
    return style_cpp.Source(os.path.join(root, path), path)


@functools.lru_cache(maxsize=None)
def read_project(root, folder):
    """Return {path: records} of the C++ files of a project, without build folders and without Catch2."""
    found = {}
    for parent, folders, names in os.walk(os.path.join(root, folder)):
        folders[:] = sorted(name for name in folders if not re.match(r'^(\..*|build(-.*)?)$', name))
        for name in sorted(names):
            path = os.path.relpath(os.path.join(parent, name), root).replace(os.sep, '/')
            if style_cpp.is_source(path):
                found[path] = read_records(read_source(root, path))
    return found


def get_folder(path):
    """Return the folder of the project of a file."""
    return '/'.join(path.split('/')[:2])


def get_lecture(path):
    """Return the lecture in which the project of a file begins."""
    name = (path.split('/') + ['', ''])[1]
    match = re.match(r'^(\d{3})_', name)
    return int(match.group(1)) if match else CASE_STUDIES.get(name, AFTER_ALL)


def is_fixture(path, record):
    """Tell whether a class is the fixture of a test file."""
    return '/tests/' in path and record.name.startswith(('Test', 'GenericTest'))


# ------------------------------------------------------- classes ----------------------------------------------------


def check_class_order(path, record, add):
    """Check the parts of a class: how an object comes and goes, then functions, then the data, each kind under its own line."""
    kinds, wrong = {}, False
    for item in record.items:
        kind = 'object' if item.begins_object(record.name) else {'function': 'function', 'member': 'data'}.get(item.kind)
        if kind is None:
            continue
        before = kinds.setdefault(item.section, kind)
        if before != kind and not wrong:
            add(item.line, 'C-406', 'two kinds of declarations under one access line')
            wrong = True
    order = [kinds[section] for section in sorted(kinds)]
    if not wrong and order != sorted(order, key=('object', 'function', 'data').index):
        add(record.line, 'C-406', 'the order is constructors with the deleted members, functions, data')

    # the setter stands below its getter
    functions = [item for item in record.get_items('function') if not item.is_copy_or_move(record.name)]
    names = [item.name for item in functions]
    for index, item in enumerate(functions):
        if re.match(r'^set[A-Z]', item.name) and 'get' + item.name[3:] in names and (
                index == 0 or names[index - 1] not in ('get' + item.name[3:], item.name)):
            add(item.line, 'C-406', '%s does not stand directly below its getter' % item.name)


def check_deleted(source, record, add):
    """Check that a class forbids copy and move with the lines of the style, or not at all."""
    deleted = [item for item in record.get_items('constructor', 'function') if item.text.endswith('= delete;')
               and item.is_copy_or_move(record.name)]
    is_test = is_fixture(source.relative_path, record)
    rule = 'T-112' if is_test else 'C-407'
    if not deleted:
        # a fixture with a base has the deleted members of the base
        if is_test and record.bases:
            return
        if is_test and get_lecture(source.relative_path) >= PROTECTED_LECTURE:
            add(record.line, rule, 'fixture without the block of its deleted copy and move operators')
        return
    lines = [line.replace('X', record.name) if not line.startswith('//') else line
             for line in (DELETED_IN_FIXTURE if is_test else DELETED_MEMBERS)]
    first = deleted[0].line - 1
    present = [source.get_line(first + index).strip() for index in range(len(lines))]
    if present != lines or len(deleted) != 4:
        add(deleted[0].line, rule, 'copy and move are deleted with four lines and the fixed comments of the style')


def check_records(root, source, add):
    """Check the classes and structs of a file."""
    path = source.relative_path
    project = read_project(root, get_folder(path))
    everything = [record for records in project.values() for record in records]
    classes = {record.name: record for record in everything}
    derived = {base for record in everything for base in record.bases}
    for record in project.get(path, ()):
        for item in record.get_items('type'):
            add(item.line, 'C-414', 'type inside of a class, it stands before the class')
        if record.kind == 'struct':
            for item in record.get_items('function', 'constructor', 'destructor'):
                add(item.line, 'C-414', 'function in a struct, a struct is only data')
            continue
        check_class_order(path, record, add)
        check_deleted(source, record, add)
        for item in record.get_items('constructor'):
            if not (re.search(r'\b%s\(\)' % record.name, item.text) or item.text.startswith('explicit ')
                    or item.is_copy_or_move(record.name)):
                add(item.line, 'C-408', 'constructor with parameters without explicit')
        check_fixture(path, record, add)
        if '/tests/' in path:
            continue

        # a class is the last one, or a base
        if record.name not in derived and not record.is_final:
            add(record.line, 'C-407', 'class that nobody derives from without final')
        if record.name in derived and record.get_items('member') and not record.name.startswith('Generic'):
            add(record.line, 'C-407', 'base with common state whose name does not start with Generic')
        check_virtual(record, classes, add)


def check_virtual(record, classes, add):
    """Check virtual, override and final."""
    inherited, bases = set(), list(record.bases)
    while bases:
        base = classes.get(bases.pop())
        if base is not None:
            bases += base.bases
            inherited |= {'~' if item.kind == 'destructor' else item.name for item in base.items if re.match(r'^virtual\b', item.plain)}
    for item in record.get_items('function', 'destructor'):
        word = re.search(r'\) ?(?:const ?)?(?:noexcept ?)?(override|final)\b', item.text)
        name = '~' if item.kind == 'destructor' else item.name
        if word and re.search(r'\bvirtual\b', item.text):
            add(item.line, 'C-404', 'virtual together with %s' % word.group(1))
        elif word is None and name in inherited:
            add(item.line, 'C-404', 'function that replaces a virtual one without final or override')
        elif word and word.group(1) == 'override' and record.is_final:
            add(item.line, 'C-404', 'override in the last class, it is final')


def check_fixture(path, record, add):
    """Check that the members of a fixture are protected, from the lecture on that teaches it."""
    if not is_fixture(path, record) or get_lecture(path) < PROTECTED_LECTURE:
        return
    for item in record.items:
        if item.kind in ('member', 'constant') or item.kind == 'function' and not item.is_copy_or_move(record.name):
            if item.section < 0 or record.sections[item.section][0] != 'protected':
                add(item.line, 'T-112', 'constants, helpers and members of a fixture are protected')
                return


def check_headers(source, add):
    """Check that a header only declares, and that its // lines have one of the known texts."""
    if not source.relative_path.endswith('.h'):
        return
    records, bodies = read_records(source), []
    for record in records:
        for item in record.items:
            if item.has_body and not record.is_template and record.kind == 'class':
                add(item.line, 'C-301', 'function with its body in the header')
            elif item.kind == 'destructor' and item.text.endswith('= default;') and not record.is_template:
                add(item.line, 'C-301', '= default of a destructor stands in the source')
    for definition in read_definitions(source):
        bodies.append((definition.first_line, definition.end))
        if not source.get_code_line(definition.line - 1).startswith('template'):
            add(definition.line, 'C-301', 'function with its body in the header')
    bodies += [(first, end) for _, first, end, _ in style_cpp.list_functions(source)]
    for comment in source.comments:
        line = source.get_line(comment.first_line).strip()
        if (comment.kind == 'line' and comment.alone and not HEADER_COMMENT.match(line)
                and not any(first <= comment.first_line <= end for first, end in bodies)):
            add(comment.first_line, 'C-514', '// line in a header, above a declaration stands a block comment')


def check_function_comments(source, add):
    """Check that every declared function has a block comment, an overload directly below shares the one of the first."""
    records, declared = read_records(source), []
    for record in records:
        declared += [(item.line, item.name) for item in record.get_items('constructor', 'function')
                     if not re.search(r'= (delete|default);$', item.text) and not re.match(r'^(using|friend)\b', item.text)]
    for number, line in enumerate(source.code_lines, 1):
        found = style_cpp.FUNCTION.match(line)
        name = found.group('name') if found and not found.group(1) else 'main'
        if (name != 'main' and '::' not in name and not name.isupper() and not re.match(r'^(TEST_CASE|SCENARIO)', line)
                and not any(record.line <= number <= record.end for record in records)):
            rest = '\n'.join(source.code_lines[number - 1:])
            is_static = line.startswith('static ')
            if is_static or re.match(r'[^;{]*\)[^;{(]*;', rest):
                declared.append((number, name))
    before = ('', 0)
    for number, name in sorted(declared):
        above = number - 1
        while re.match(r'^\s*(\[\[nodiscard\]\]|template\b.*>)$', source.get_code_line(above).rstrip()):
            above -= 1
        is_overload = before[0] == name and source.get_line(number - 1).strip() != ''
        if source.get_line(above).strip() != '*/' and not is_overload:
            add(number, 'C-309', 'function without a block comment above its declaration')
        before = (name, number)


# ------------------------------------------------- functions and their bodies ---------------------------------------


def check_switches(source, add):
    """Check that UNKNOWN stands on default at the end of a switch, only lecture 81 leaves default out."""
    if get_lecture(source.relative_path) <= SWITCH_LECTURE:
        return
    for number, line in enumerate(source.code_lines, 1):
        match = re.match(r'^(\s*)switch \(.*\) \{$', line)
        if match is None:
            continue
        # the braces of the cases stand in the same column, so the depth says where the switch ends
        row, depth = number, 1
        while depth > 0 and row < len(source.lines):
            row += 1
            line = source.get_code_line(row)
            if re.match(r'^%scase [\w:]*::UNKNOWN:' % match.group(1), line) and source.get_code_line(row + 1) != match.group(1) + 'default: {':
                add(row, 'C-610', 'UNKNOWN stands on "default: {" at the end of the switch')
            depth += line.count('{') - line.count('}')


def check_marks(root, source, add):
    """Check that a mark such as ';' that two functions of the sources know has a name."""
    path = source.relative_path
    if '/tests/' in path or not path.endswith('.cpp'):
        return
    places = {}
    for name in read_project(root, get_folder(path)):
        if '/tests/' in name or not name.endswith('.cpp'):
            continue
        one = read_source(root, name)
        for _, first, end, _ in style_cpp.list_functions(one):
            for row in range(first, end):
                # the code view has no characters of a literal, so the place of the quotes comes from it
                for match in MARK.finditer(one.get_line(row)):
                    if one.get_code_line(row)[match.start():match.end()] == "' '":
                        places.setdefault(match.group(1), []).append((name, first, row))
    for mark, found in places.items():
        if len({place[:2] for place in found}) > 1:
            for name, _, row in found:
                if name == path:
                    add(row, 'C-611', "the mark '%s' stands in several functions, it is a constant with a name" % mark)


def check_order(root, source, add):
    """Check that a source defines its functions in the order in which they are declared."""
    path = source.relative_path
    match = re.match(r'^((?:[^/]+/){2})src/(?:.+/)?(\w+)\.cpp$', path)
    declared = []
    if match:
        header = '%sinclude/%s.h' % match.groups()
        if not os.path.isfile(os.path.join(root, header)):
            return
        head = read_source(root, header)
        records = read_records(head)
        for record in records:
            declared += [(item.line, record.name, item.name) for item in record.get_items('constructor', 'destructor', 'function')
                         if not item.text.endswith(('= delete;', '= default;', '= 0;')) and not item.has_body]
    elif '/tests/' not in path:
        head, records = source, []
    else:
        return
    for number, line in enumerate(head.code_lines, 1):
        found = style_cpp.FUNCTION.match(line)
        if found and not found.group(1) and not any(record.line <= number <= record.end for record in records):
            rest = '\n'.join(head.code_lines[number - 1:])[found.start('name'):]
            if re.match(r'[^;{]*\)[^;{(]*;', rest) and not re.match(r'(static_assert|TEST_CASE)', found.group('name')):
                declared.append((number, '', found.group('name')))
    order = [(owner, name) for _, owner, name in sorted(declared)]
    definitions = [definition for definition in read_definitions(source)
                   if (get_owner(definition, records), definition.name) in order]
    order = [pair for pair in order if pair in [(get_owner(one, records), one.name) for one in definitions]]
    for definition, pair in zip(definitions, order):
        if (get_owner(definition, records), definition.name) != pair:
            add(definition.line, 'C-217', 'the definitions have another order than the declarations, %s is the next one' % pair[1])
            return


def get_owner(definition, records):
    """Return the class of a definition, an empty text for a free function."""
    return definition.owner if definition.owner in [record.name for record in records] else ''


def check_own_members(root, source, add):
    """Check that members are used with this->, and static ones with the name of the class."""
    path = source.relative_path
    records = {record.name: record for group in read_project(root, get_folder(path)).values() for record in group
               if record.kind == 'class'}
    bodies = [(definition.owner, definition.line, definition.end) for definition in read_definitions(source)
              if definition.owner in records]
    for record in read_records(source):
        bodies += [(record.name, item.line, item.end) for item in record.items if item.has_body]
    for owner, first, end in bodies:
        record = records[owner]
        constants = {item.name for item in record.get_items('constant')}
        static = constants | {item.name for item in record.items if item.name and item.plain.startswith('static ')}
        functions = {item.name for item in record.get_items('function')
                     if item.name.isidentifier() and not item.is_copy_or_move(owner)}
        members = {item.name for item in record.get_items('member')} | functions | constants
        text = '\n'.join(source.code_lines[first - 1:end])

        # a parameter or a local value hides the member with its name
        opening = text.find('(') + 1
        body = re.search(r'\n\s*\{', text)
        body = body.start() if body else len(text)
        hidden = set(re.findall(r'[\w>&*] ?[&*]?(\w+)(?= ?[,)=])', text[opening:body])) if opening else set()
        hidden |= set(re.findall(r'[\w>](?<!\breturn)(?<!\bcase)(?<!\bthrow) [&*]?(\w+)(?= = |;|\(|\{| : )', text[body:]))
        for match in re.finditer(r'(?<![\w.>:~])(?<!this->)(\w+)\b', text):
            name = match.group(1)

            # bank in bank::Account is a namespace, also where a member has the same name
            if name not in members or match.start() < opening or text[match.end():match.end() + 2] == '::':
                continue
            is_call = text[match.end():match.end() + 1] == '(' and name in functions
            if not is_call and (name in hidden or match.start() < body and name not in constants):
                continue

            # a type in front of the name declares something new
            before = text[:match.start()]
            if re.search(r'[\w>] $', before) and not re.search(r'\b(return|case|throw) $', before):
                continue
            add(first + text[:match.start()].count('\n'), 'C-409', '%s without %s' % (
                name, owner + '::' if name in static else 'this->'))
        for name in static:
            for match in re.finditer(r'this->%s\b' % re.escape(name), text):
                add(first + text[:match.start()].count('\n'), 'C-409', '%s is static, it is used with %s::' % (name, owner))


def check_braces(root, source, add):
    """Check that the constructor of a class of the project gets its arguments in brackets, braces are for structs and lists."""
    classes = [record.name for records in read_project(root, get_folder(source.relative_path)).values() for record in records
               if record.kind == 'class']
    if not classes:
        return
    pattern = re.compile(r'(?<!class )(?<!struct )(?<!namespace )\b(?:%s)(?: [a-z]\w*)?\{' % '|'.join(classes))
    for number, line in enumerate(source.code_lines, 1):
        if pattern.search(line):
            add(number, 'C-607', 'constructor of a class with braces, its arguments stand in brackets')


def check_bodies(source, add):
    """Check the length of every function, and that nothing is chosen with else after a return."""
    for _, first, end, _ in style_cpp.list_functions(source):
        if end - first > MAXIMUM_BODY_LINES:
            add(first - 1, 'C-613', 'function of %d lines, at most %d' % (end - first, MAXIMUM_BODY_LINES))
    for number, line in enumerate(source.code_lines, 1):
        match = re.match(r'^(\s*)(\} )?else\b', line)
        if match is None:
            continue
        row = number - 1
        while row > 0 and not re.match(r'^%s    [^\s})]' % match.group(1), source.get_code_line(row)):
            row -= 1
        if re.match(r'^\s*(return|break|continue|throw)\b', source.get_code_line(row)):
            add(number, 'C-606', 'else after a branch that has left already')


def check_loops(source, add):
    """Check that a loop over the elements is an algorithm, and that an algorithm that only reads says so."""
    is_later = get_lecture(source.relative_path) > ALGORITHM_LECTURE
    for number, line in enumerate(source.code_lines, 1):
        match = re.match(r'^(\s*)for \(((?:[^;:]|::)+[^:]) ?: (?!:)[^;]*', line)
        if match and is_later:
            end = next((row for row in range(number + 1, len(source.lines) + 1)
                        if source.get_code_line(row).startswith(match.group(1) + '}')), number)
            body = source.code_lines[number:end - 1]
            is_right = re.search(r'\bauto &?\[|directory_entry\b', match.group(2)) or any(
                re.search(r'\b(continue|return|break)\b', text) for text in body)
            if not is_right:
                add(number, 'C-701', 'range-based for, an algorithm says what happens: for_each, any_of, accumulate')

    # a loop whose number nobody reads counts from 0
    for number, line in enumerate(source.code_lines, 1):
        match = re.match(r'^(\s*)for \([\w:]+ (\w+) = 1; ', line)
        if match and get_lecture(source.relative_path) >= INDEX_LECTURE:
            end = next((row for row in range(number + 1, len(source.lines) + 1)
                        if source.get_code_line(row).startswith(match.group(1) + '}')), number)
            if not re.search(r'\b%s\b' % match.group(2), '\n'.join(source.code_lines[number:end - 1])):
                add(number, 'C-706', 'loop from 1 whose number nobody reads, it starts at 0: worker = 0; worker < workerCount')

    # each statement that asks for the start or the end of a container
    text, functions = '\n'.join(source.code_lines), style_cpp.list_functions(source)
    for match in re.finditer(r'\b(\w+)(\(\))?(?:\.|->)(begin|end)\(\)', text):
        start = max(text.rfind(sign, 0, match.start()) for sign in (';', '{', '}'))
        end = min([place for place in (text.find(sign, match.end()) for sign in (';', '{')) if place >= 0] or [len(text)])
        statement = text[start + 1:end]
        line = text.count('\n', 0, match.start()) + 1
        owner, first = next(((head, first) for head, first, last, _ in functions if first <= line < last), ('', line))
        variables = re.findall(r'::iterator\s+(\w+)', '\n'.join(source.code_lines[first - 1:line]))
        if WRITING.search(statement) or any(re.search(r'\b%s\b' % name, statement) for name in variables if 'return' not in statement):
            continue
        if re.search(r'\bstd::(for_each|find|find_if|lower_bound)\(', statement) and re.search(r'\]\((?!const )[^)]*&', statement):
            continue
        if statement.lstrip().startswith('return') and '::iterator' in owner:
            continue
        add(line, 'C-707', '%s() where nothing is written, use c%s()' % (match.group(3), match.group(3)))


def check_converters(source, add):
    """Check the converters of an enum: the name of the parameter, and that no map takes their place."""
    for number, line in enumerate(source.code_lines, 1):
        match = re.search(r'\b(?:from|to)([A-Z]\w*Type)\((?:const )?[\w:]+ [&*]?(\w+)\)', line)
        if match and match.group(2) != match.group(1)[0].lower() + match.group(1)[1:]:
            add(number, 'C-912', 'the parameter of a converter has the name of the type')
        match = re.search(r'\bget\w*(?:Text|Word)\((?:const )?(?:\w+::)*([A-Z]\w*Type) (\w+)\)', line)
        if match and match.group(2) != match.group(1)[0].lower() + match.group(1)[1:]:
            add(number, 'C-912', 'the parameter of getText has the name of the type')
        if re.search(r'std::(unordered_)?map<[^;]*\b\w+Type>', line) and re.search(r'std::(unordered_)?map<[^,]*std::string', line):
            add(number, 'C-912', 'map from texts to an enum, a converter does this')


def check_output(source, add):
    """Check that only main or a class called Terminal prints."""
    path = source.relative_path
    if '/src/' not in path or re.search(r'Terminal\.cpp$', path):
        return
    for number, line in enumerate(source.code_lines, 1):
        if re.search(r'\bstd::(cout|cerr|clog)\b', line):
            add(number, 'C-905', 'a class that calculates does not print, only main or a class called Terminal does')


def check(root, path):
    """Check one C++ file, return the findings as (path, line, rule, message)."""
    findings, source = [], read_source(root, path)

    def add(number, rule, message):
        findings.append((path, number, rule, message))

    check_records(root, source, add)
    check_headers(source, add)
    check_function_comments(source, add)
    check_switches(source, add)
    check_marks(root, source, add)
    check_order(root, source, add)
    check_own_members(root, source, add)
    check_braces(root, source, add)
    check_bodies(source, add)
    check_loops(source, add)
    check_converters(source, add)
    check_output(source, add)
    return findings


def check_projects(root, checked):
    """Check that every project has tests, from the lecture on that teaches them. checked are the files of the check."""
    findings = []
    for folder in sorted(set(get_folder(path) for path in checked if path.count('/') >= 2)):
        names = [os.path.basename(path) for path in read_project(root, folder)]
        if get_lecture(folder) > CATCH2_LECTURE and folder.startswith(('lectures/', 'case-studies/')) and not any(
                re.match(r'^test_(?!main\b)\w+\.cpp$', name) for name in names):
            findings.append((folder, 0, 'T-114', 'project without tests'))
        elif get_lecture(folder) > CATCH2_LECTURE:
            findings += check_converter_tests(root, folder) + check_equal_fixtures(root, folder)
    return findings


def check_converter_tests(root, folder):
    """Check that the tests ask the converters of an enum for every value, and for the texts that are no value."""
    findings, sources = [], {path: read_source(root, path) for path in read_project(root, folder)}
    tests, written = ('\n'.join('\n'.join(lines) for path, lines in one if '/tests/' in path) for one in (
        [(path, source.code_lines) for path, source in sources.items()], [(path, source.lines) for path, source in sources.items()]))
    for path, source in sources.items():
        for number, line in enumerate(source.code_lines, 1):
            match = (re.match(r'^(?!\s|static )[^=]*\b(?P<name>(?:from|to)(?P<type>[A-Z]\w*Type))\([^)]*\);$', line)
                     or re.match(r'^(?!\s|static )[^=]*\b(?P<name>get\w*(?:Text|Word))\((?:\w+::)*(?P<type>[A-Z]\w*Type) \w+\);$', line))
            if match is None or '/tests/' in path:
                continue
            start = next(((one, row) for one, other in sources.items() for row, text in enumerate(other.code_lines, 1)
                          if re.match(r'^enum class %s\b[^;]*\{$' % match.group('type'), text)), None)
            if start is None:
                continue
            values = []
            for text in sources[start[0]].code_lines[start[1]:]:
                if text.startswith('}'):
                    break
                values += re.findall(r'^\s*([A-Z]\w*)', text)
            missing = [value for value in values if not re.search(r'\b%s\([^;]*\b%s::%s\b' % (
                match.group('name'), match.group('type'), value), tests)]
            if missing:
                findings.append((path, number, 'C-912', 'no test asks %s for %s' % (match.group('name'), ', '.join(missing))))

            # what a user types by mistake is no value: another word, capital letters, a blank in front or behind, and nothing
            if match.group('name').startswith('to') and re.search(r'\bstd::string(_view)? ', line) and 'UNKNOWN' in values:
                asked = {text for text, value in re.findall(r'\b%s\("([^"]*)"\)\s*==\s*(?:\w+::)*%s::(\w+)' % (
                    match.group('name'), match.group('type')), written) if value == 'UNKNOWN'}
                kinds = (('another word', any(re.match(r'^[a-z]\w*$', text) for text in asked)), ('capital letters', any(re.search(r'[A-Z]', text) for text in asked)),
                         ('a blank beside the word', any(text.strip() and text != text.strip() for text in asked)), ('an empty text', '' in asked))
                left = [name for name, is_there in kinds if not is_there]
                if left:
                    findings.append((path, number, 'C-912', 'no test shows that %s gives UNKNOWN for %s' % (match.group('name'), ', '.join(left))))
    return findings


def check_equal_fixtures(root, folder):
    """Check that a file has no two fixtures with the same members, they share a base GenericTestX."""
    findings = []
    for path, records in read_project(root, folder).items():
        seen = {}
        for record in records:
            members = tuple(item.text for item in record.get_items('member'))
            if is_fixture(path, record) and members and seen.setdefault(members, record) is not record:
                findings.append((path, record.line, 'T-112', 'fixture with the members of %s, both get a base GenericTestX' % seen[members].name))
    return findings
