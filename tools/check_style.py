"""Check the style of the C++ and the CMake files, the rules are in docs/STYLE-CPP.md and docs/STYLE-CMAKE.md.

    python3 tools/check_style.py [--fix] [FILE ...]

Each finding is printed as path:line: rule: message, the exit code is 1 when there is a finding.
--fix first repairs what is only layout: the C++ files with clang-format 18, the CMake files with a formatter of its own.
Without files everything is checked: lectures/, case-studies/ and the CMake files of dep/ and tools/.
clang-tidy 18 and the compiler find the places where const is missing (tools/style_const.py), --no-const leaves this out.
style-exceptions.txt lists the places where a lecture has to show what a rule forbids.
"""

import argparse
import hashlib
import os
import re
import sys

import style_cmake
import style_const
import style_cpp
import style_design

# folders with one project in each folder below them
PROJECT_FOLDERS = ('lectures', 'case-studies')

# files outside the projects that follow the style too
SHARED_FILES = ('dep/Catch2.cmake', 'tools/course_settings.cmake', 'tools/mingw-w64.cmake', 'tools/strict_warnings.cmake')

EXCEPTIONS_FILE = 'style-exceptions.txt'

# files of Catch2 v3.7.1 that a folder may hold next to their licence, with their SHA-256, every other file is checked
CATCH2_FILES = {
    'catch_amalgamated.hpp': '91d47e2ddfb2949df22ff582d6c292554184da743e11d3811dcdd06b5b0a159b',
    'catch_amalgamated.cpp': '450fc5f213a87668f0f48c91a2afa4f4226186fef453d36e6fa3bc184ccdb9ba',
    'catch2/catch_all.hpp': '2801444affa345995b94f3649eb75aa3c3a3bafed64f30e21cd2d394688cdc1b',
}
CATCH2_LICENCE = ('LICENSE.txt', 'c9bff75738922193e67fa726fa225535870d2aa1059f91452c411736284ad566')

# every rule that is checked, only these can have an exception
RULES = style_cpp.RULES + style_design.RULES + style_const.RULES + style_cmake.RULES


def is_cpp(path):
    """Tell whether a path is a C++ file."""
    return path.endswith(('.h', '.cpp'))


def is_cmake(path):
    """Tell whether a path is a CMake file."""
    return path.endswith('.cmake') or os.path.basename(path) == 'CMakeLists.txt'


def split_catch2(path):
    """Return the folder and the name of a file that is named like one of Catch2, None for another file."""
    return next(((path[:-len(name)], name) for name in CATCH2_FILES if ('/' + path).endswith('/' + name)), None)


def has_sum(path, expected):
    """Tell whether a file has this sum, with any line ends."""
    if not os.path.isfile(path):
        return False
    with open(path, 'rb') as file:
        return hashlib.sha256(file.read().replace(b'\r\n', b'\n')).hexdigest() == expected


def check_catch2(root, path):
    """Check a file that is named like one of Catch2, return the findings."""
    folder, name = split_catch2(path)
    licence, licence_sum = CATCH2_LICENCE
    if (has_sum(os.path.join(root, path), CATCH2_FILES[name])
            and has_sum(os.path.join(root, folder, licence), licence_sum)):
        return []
    return [(path, 1, 'S-002', 'not the unchanged file of Catch2 v3.7.1 with its %s' % licence)]


def list_files(root):
    """Return the paths of all files that follow the style."""
    paths = [path for path in SHARED_FILES if os.path.exists(os.path.join(root, path))]
    for folder in PROJECT_FOLDERS:
        for base, folders, names in os.walk(os.path.join(root, folder)):
            folders[:] = sorted(name for name in folders if not re.match(r'^(\..*|build(-.*)?)$', name))
            relative = os.path.relpath(base, root).replace(os.sep, '/')
            paths += [path for path in ('%s/%s' % (relative, name) for name in sorted(names))
                      if is_cpp(path) or is_cmake(path) or split_catch2(path)]
    return paths


def read_exceptions(root):
    """Return the exceptions as (path, rule) and the findings of the file itself."""
    exceptions, findings = [], []
    path = os.path.join(root, EXCEPTIONS_FILE)
    if not os.path.exists(path):
        return exceptions, findings
    with open(path, encoding='utf-8') as file:
        for number, line in enumerate(file, 1):
            if line.strip() == '' or line.startswith('#'):
                continue
            fields = line.split(None, 2)
            if len(fields) < 3 or not set(fields[1].split(',')) <= set(RULES):
                findings.append((EXCEPTIONS_FILE, number, 'S-001', 'the line is not "path rule reason"'))
            elif not os.path.exists(os.path.join(root, fields[0])):
                findings.append((EXCEPTIONS_FILE, number, 'S-001', 'the path does not exist'))
            else:
                exceptions += [(fields[0], rule) for rule in fields[1].split(',')]
    return exceptions, findings


def is_excepted(finding, exceptions):
    """Tell whether an exception allows a finding."""
    return any(finding[2] == rule and (finding[0] == path or (path.endswith('/') and finding[0].startswith(path)))
               for path, rule in exceptions)


def main():
    """Check the files and print the findings."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('files', nargs='*', help='files to check, every file without one')
    parser.add_argument('--fix', action='store_true', help='repair the layout first')
    parser.add_argument('--no-const', action='store_true', help='do not look for missing const, this is faster')
    parser.add_argument('--jobs', type=int, default=min(4, os.cpu_count() or 1), help='default: %(default)s')
    parser.add_argument('--root', default=os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                        help='folder of the repository (default: the repository of this tool)')
    arguments = parser.parse_args()
    root = os.path.abspath(arguments.root)
    paths = [os.path.relpath(os.path.abspath(path), root).replace(os.sep, '/') for path in arguments.files]
    for path in paths:
        if not os.path.isfile(os.path.join(root, path)) or not (is_cpp(path) or is_cmake(path) or split_catch2(path)):
            parser.error('%s is not a C++ or CMake file' % path)
    paths = paths or list_files(root)
    exceptions, findings = read_exceptions(root)

    # check every file, the C++ files need the formatter
    formatter = None
    if any(is_cpp(path) for path in paths):
        formatter = style_cpp.find_formatter()
        if formatter is None:
            print('clang-format 18 is not installed: python3 -m pip install clang-format==18.1.8, or name it with '
                  'CLANG_FORMAT', file=sys.stderr)
            return 2
    tidy, compiler = style_const.find_tidy(), style_const.find_compiler()
    is_const_checked = formatter is not None and not arguments.no_const
    if is_const_checked and (tidy is None or compiler is None):
        print('clang-tidy 18 and a C++ compiler find missing const: sudo apt install clang-tidy-18 g++, or name them with '
              'CLANG_TIDY and CXX, or use --no-const', file=sys.stderr)
        return 2
    if is_const_checked and not os.path.isfile(os.path.join(root, style_const.CATCH2_HEADER)):
        print('Catch2 is missing: git submodule update --init', file=sys.stderr)
        return 2
    for path in paths:
        if split_catch2(path):
            findings += check_catch2(root, path)
        elif is_cpp(path):
            layout_excepted = is_excepted((path, 0, 'C-101'), exceptions)
            findings += style_cpp.check(root, path, formatter, arguments.fix and not layout_excepted)
            findings += style_design.check(root, path)
        else:
            layout_excepted = is_excepted((path, 0, 'M-101'), exceptions)
            findings += style_cmake.check(root, path, arguments.fix and not layout_excepted)
    if is_const_checked:
        cpp_paths = [path for path in paths if is_cpp(path) and not split_catch2(path)]
        findings += style_const.check(root, cpp_paths, tidy, compiler, arguments.jobs)
    if not arguments.files:
        findings += style_cpp.check_projects(root, PROJECT_FOLDERS, paths)
        findings += style_design.check_projects(root, paths)

    # show the findings
    findings = sorted(set(finding for finding in findings if not is_excepted(finding, exceptions)))
    for finding in findings:
        print('%s:%d: %s: %s' % finding)
    print('style: %d findings in %d files' % (len(findings), len(paths)))
    return 1 if findings else 0


if __name__ == '__main__':
    sys.exit(main())
