"""Find the places where const is missing (C-308, C-411, C-412 and C-607 of docs/STYLE-CPP.md), used by check_style.py.

clang-tidy 18 finds the variables that nothing changes, the member functions that change nothing and the objects that are
copied without a reason. It says nothing about members, so there the compiler decides: in a copy of the project each
member of a class or struct gets const, and when every file still compiles, nothing changes this member after the constructor.
A project that did not change since the last check is not read again, build/style-const.json keeps its findings.
"""

import concurrent.futures
import hashlib
import json
import os
import re
import shutil
import subprocess
import tempfile

import style_cpp

RULES = ('C-411', 'C-412', 'C-607')

# results of the last check
CACHE_FILE = 'build/style-const.json'

# Catch2 in one header, the check needs no build of it
CATCH2_HEADER = 'dep/Catch2/extras/catch_amalgamated.hpp'

# check of clang-tidy, rule and message, {} is the name that clang-tidy found
CHECKS = {
    'misc-const-correctness': ('C-607', 'nothing changes %s, so it is const'),
    'readability-make-member-function-const': ('C-412', '%s changes nothing, so it is a const member function'),
    'performance-unnecessary-value-param': ('C-308', '%s is copied, so it is a const reference'),
    'performance-for-range-copy': ('C-607', '%s is copied, so it is a const reference'),
}

# sources of the other system
FOREIGN_SOURCES = re.compile(r'(^|/)src/%s/' % ('posix' if os.name == 'nt' else 'windows'))

# line of clang-tidy: path, line, kind, text and check
MESSAGE = re.compile(r'^(.+?):(\d+):\d+: (warning|error): (.*) \[([\w.,-]+)\]$')

# member of a class or struct without const, a pointer and a reference stay as they are
CLASS_MEMBER = re.compile(r'^    (?!(const|constexpr|mutable|using|static|friend|return)\b)(?!.*_ptr<)[\w:<>, ]+ \w+( = [^;]*)?;')


def find_tidy():
    """Return the clang-tidy 18 of this computer, None without one."""
    for name in (os.environ.get('CLANG_TIDY'), 'clang-tidy-18', 'clang-tidy'):
        path = shutil.which(name) if name else None
        if path is None:
            continue
        version = subprocess.run([path, '--version'], stdout=subprocess.PIPE, universal_newlines=True, check=False).stdout
        if re.search(r'version 18\.', version):
            return path
    return None


def find_compiler():
    """Return the C++ compiler of this computer, CXX may name another one, None without one."""
    return next((path for path in map(shutil.which, [os.environ.get('CXX') or 'g++', 'clang++']) if path), None)


def list_files(base):
    """Return the paths of the C++ files of a project, without its build folders."""
    paths = []
    for parent, folders, names in os.walk(base):
        folders[:] = [name for name in folders if not re.match(r'^(\..*|build(-.*)?)$', name)]
        paths += [os.path.join(parent, name) for name in names if style_cpp.is_source(name)]
    return sorted(paths)


def list_members(text):
    """Return the lines of the members of all classes and structs that are not const, as numbers from 1."""
    numbers, inside = [], False
    for number, line in enumerate(style_cpp.scan_source(text)[0].split('\n'), 1):
        if re.match(r'^(class|struct) \w+[^;]*$', line):
            inside = True
        elif line.startswith('}'):
            inside = False
        elif inside and CLASS_MEMBER.match(line) and line.count('(') == line.count(')'):
            numbers.append(number)
    return numbers


def run_tidy(tidy, folder, file, options):
    """Return the findings of clang-tidy in the project of a file as (path, line, rule, message), None when it cannot compile it."""
    command = [tidy, '--quiet', '--checks=-*,' + ','.join(CHECKS), '--config={}', '--header-filter=.*', file, '--'] + options
    output = subprocess.run(command, cwd=folder, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, universal_newlines=True,
                            check=False).stdout
    findings = []
    for match in filter(None, map(MESSAGE.match, output.split('\n'))):
        if match.group(3) == 'error':
            return None
        path = os.path.relpath(os.path.join(folder, match.group(1)), folder).replace(os.sep, '/')
        rule, message = CHECKS[match.group(5).split(',')[0]]
        name = re.search(r"'(\w+)'", match.group(4))
        if not path.startswith('../'):
            findings.append((path, int(match.group(2)), rule, message % (name.group(1) if name else 'the value')))
    return findings


def find_places(root, project, tidy, compiler, executor):
    """Return the places of a project where const is missing, and the sources that the compiler does not accept."""
    base = os.path.join(root, project)
    files = [os.path.relpath(path, base).replace(os.sep, '/') for path in list_files(base)]
    sources = [file for file in files if file.endswith('.cpp') and not FOREIGN_SOURCES.search(file)]
    with tempfile.TemporaryDirectory(prefix='style-const-') as folder:
        os.makedirs(os.path.join(folder, 'catch2'))
        with open(os.path.join(folder, 'catch2', 'catch_all.hpp'), 'w', encoding='utf-8') as file:
            file.write('#include "%s"\n' % os.path.join(root, CATCH2_HEADER).replace(os.sep, '/'))
        options = ['-std=c++17', '-isystem', folder]
        answers = list(executor.map(lambda file: run_tidy(tidy, base, file, options), sources))
        refused = [file for file, answer in zip(sources, answers) if answer is None]
        found = set(finding for answer in answers if answer for finding in answer)

        # the members, one at a time in a copy of its own
        def is_never_changed(place):
            """Tell whether every file still compiles when one member is const."""
            index, path, number = place
            copy = os.path.join(folder, 'copy-%d' % index)
            for file in files:
                os.makedirs(os.path.dirname(os.path.join(copy, file)), exist_ok=True)
                shutil.copy(os.path.join(base, file), os.path.join(copy, file))
            with open(os.path.join(copy, path), encoding='utf-8') as file:
                lines = file.read().split('\n')
            lines[number - 1] = '    const ' + lines[number - 1].lstrip()
            with open(os.path.join(copy, path), 'w', encoding='utf-8') as file:
                file.write('\n'.join(lines))
            is_same = all(subprocess.run([compiler, '-fsyntax-only'] + options + [file], cwd=copy, stdout=subprocess.DEVNULL,
                                         stderr=subprocess.DEVNULL, check=False).returncode == 0 for file in sources)
            shutil.rmtree(copy)
            return is_same

        places = []
        for path in files if not refused else ():
            with open(os.path.join(base, path), encoding='utf-8', errors='replace') as file:
                places += [(len(places) + index, path, number) for index, number in enumerate(list_members(file.read()))]
        for (_, path, number), answer in zip(places, executor.map(is_never_changed, places)):
            if answer:
                found.add((path, number, 'C-411', 'nothing changes this member after the constructor, so it is const'))
    return sorted(found), refused


def get_key(root, project, programs):
    """Return a text that is different when a file, a program or this check is different."""
    digest = hashlib.sha256('\0'.join(programs).encode('utf-8'))
    for path in [__file__, style_cpp.__file__] + list_files(os.path.join(root, project)):
        with open(path, 'rb') as file:
            digest.update(os.path.relpath(path, root).encode('utf-8') + b'\0' + file.read() + b'\0')
    return digest.hexdigest()


def check(root, paths, tidy, compiler, jobs):
    """Check the projects of some C++ files, return the findings as (path, line, rule, message).

    A project that the compiler does not accept is only named: tools/build.py shows why.
    """
    cache_path, cache, findings = os.path.join(root, CACHE_FILE), {}, []
    if os.path.isfile(cache_path):
        with open(cache_path, encoding='utf-8') as file:
            try:
                cache = json.load(file)
            except ValueError:
                cache = {}
    with concurrent.futures.ThreadPoolExecutor(jobs) as executor:
        for project in sorted(set('/'.join(path.split('/')[:2]) for path in paths if path.count('/') >= 2)):
            key = get_key(root, project, [tidy, compiler])
            if cache.get(project, [''])[0] != key:
                cache[project] = [key] + [list(part) for part in find_places(root, project, tidy, compiler, executor)]
                os.makedirs(os.path.dirname(cache_path), exist_ok=True)
                with open(cache_path, 'w', encoding='utf-8') as file:
                    json.dump(cache, file)
            findings += [('%s/%s' % (project, path), number, rule, message)
                         for path, number, rule, message in cache[project][1]]
            for file in cache[project][2]:
                print('%s/%s: const is not checked, because the compiler stops here' % (project, file))
    return [finding for finding in findings if finding[0] in paths]
