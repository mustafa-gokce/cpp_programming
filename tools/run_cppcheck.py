"""Run cppcheck at its deepest level over the projects, nothing may be found but the places of tools/cppcheck.txt.

    python3 tools/run_cppcheck.py [--jobs N] [PROJECT ...]

Each finding is printed as path:line: id: message, the exit code is 1 when there is a finding. Without projects all of them are
checked. The list belongs to the last state of the course, a line that fits nothing is a finding too. Another version finds other
things, so it has to be 2.22: tools/install_cppcheck.sh builds it, and CPPCHECK names a program that is not on the PATH.
"""

import argparse
import os
import re
import shutil
import subprocess
import sys
import tempfile

import style_cpp

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PROJECT_FOLDERS = ('lectures', 'case-studies')
LIST_FILE = 'tools/cppcheck.txt'
VERSION = '2.22.0'

# messages that say nothing about the code: headers that are not there, and members that one file alone does not use
IGNORED = ('missingInclude', 'missingIncludeSystem', 'unmatchedSuppression', 'checkersReport', 'unusedStructMember')

FINDING = re.compile(r'^(.+?):(\d+): (\w+): (.*)$')


def list_projects():
    """Return the folders of all projects that have a C++ file."""
    return ['%s/%s' % (folder, name) for folder in PROJECT_FOLDERS if os.path.isdir(os.path.join(ROOT, folder))
            for name in sorted(os.listdir(os.path.join(ROOT, folder)))
            if os.path.isfile(os.path.join(ROOT, folder, name, 'CMakeLists.txt'))]


def list_sources(project):
    """Return the sources of a project, without build folders and without Catch2."""
    sources = []
    for parent, folders, names in os.walk(os.path.join(ROOT, project)):
        folders[:] = [name for name in folders if not re.match(r'^(\..*|build(-.*)?)$', name)]
        sources += [os.path.relpath(os.path.join(parent, name), ROOT).replace(os.sep, '/') for name in names
                    if name.endswith('.cpp') and style_cpp.is_source(name)]
    return sorted(sources)


def read_list():
    """Return {(path, id): line number} of the places that stay."""
    places = {}
    with open(os.path.join(ROOT, LIST_FILE), encoding='utf-8') as file:
        for number, line in enumerate(file, 1):
            fields = line.split(None, 2)
            if len(fields) == 3 and not line.startswith('#'):
                places[(fields[0], fields[1])] = number
    return places


def run(cppcheck, project, jobs):
    """Return the findings in a project as (path, line, id, message)."""
    sources = list_sources(project)
    if not sources:
        return []
    with tempfile.TemporaryDirectory(prefix='cppcheck-') as folder:
        command = [cppcheck, '--std=c++17', '--language=c++', '--enable=all', '--inconclusive', '--check-level=exhaustive',
                   '--quiet', '-j%d' % jobs, '--cppcheck-build-dir=' + folder, '--template={file}:{line}: {id}: {message}']
        command += ['--suppress=' + name for name in IGNORED] + sources
        output = subprocess.run(command, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, universal_newlines=True,
                                check=False).stdout
    found = set()
    for match in filter(None, map(FINDING.match, output.split('\n'))):
        path, line, name, message = match.groups()

        # the parameters of main are always the same
        if not (name.startswith('constParameter') and "'argv'" in message):
            found.add((path.replace(os.sep, '/'), int(line), name, message))
    return sorted(found)


def main():
    """Check the projects and print the findings."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('projects', nargs='*', metavar='PROJECT', help='for example lectures/001_subject')
    parser.add_argument('--jobs', type=int, default=min(4, os.cpu_count() or 1), help='default: %(default)s')
    arguments = parser.parse_args()
    cppcheck = shutil.which(os.environ.get('CPPCHECK') or 'cppcheck')
    version = subprocess.run([cppcheck, '--version'], stdout=subprocess.PIPE, universal_newlines=True, check=True).stdout if cppcheck else ''
    if not re.search(r'\b%s\b' % re.escape(VERSION), version):
        print('cppcheck %s is not installed: bash tools/install_cppcheck.sh, or name it with CPPCHECK' % VERSION, file=sys.stderr)
        return 2
    projects = [project.rstrip('/') for project in arguments.projects] or list_projects()
    places, used, count = read_list(), set(), 0
    for project in projects:
        for path, line, name, message in run(cppcheck, project, arguments.jobs):
            if (path, name) in places:
                used.add((path, name))
                continue
            print('%s:%d: %s: %s' % (path, line, name, message))
            count += 1
    for place, number in sorted(places.items()):
        if place not in used and '/'.join(place[0].split('/')[:2]) in projects:
            print('%s:%d: nothing is found there any more: %s %s' % (LIST_FILE, number, place[0], place[1]))
            count += 1
    print('cppcheck: %d findings in %d projects' % (count, len(projects)))
    return 1 if count else 0


if __name__ == '__main__':
    sys.exit(main())
