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

# comment that steers a tool rather than describes the code, it stands only behind a macro that a library asks for
DIRECTIVE_COMMENT = re.compile(r'^\s*NOLINT\b')

# code that somebody has switched off with //, an ordinary sentence may name begin() or ++index
DEAD_CODE = re.compile(r'^(std::\w+ (<<|>>) |[\w:.>-]+\([^)]*\);?$|(const )?[\w:<>]+( \w+)? [+-]?= [^=]\S*$|'
                       r'(if|for|while|switch) \(.*\)( \{)?$|\}$|#include\b)')

# a capitalized ordinary word, acronyms, constants and type names stay allowed
CAPITALIZED_WORD = re.compile(r'^[A-Z][a-z]+([\s,.;:]|$)')

# two sentences on one line
TWO_SENTENCES = re.compile(r'[a-z0-9)\]"]\.\s+[A-Z]')

# lines a comment line may follow inside a body: an opening brace, a label or a preprocessor line
OPENING_LINE = re.compile(r'(\{|^\s*(public|protected|private)\s*:|^\s*(case\b.*|default\s*):|^\s*#.*)$')

# sources of one system only
PLATFORM_SOURCES = r'/src/(posix|windows)/'

# idioms: rule, message, pattern, scope, view, lines that may hold it, paths that may hold it
IDIOMS = (
    ('C-208', '#ifdef or #if !defined', r'^\s*#\s*(ifdef|if\s*!\s*defined)', 'all', 'line', None, None),
    ('C-208', '#ifndef outside the guard', r'^\s*#\s*ifndef ', 'all', 'line', r'_H$', None),
    ('C-211', 'using-declaration', r'^\s*using \w+(::\w+)+;', 'all', 'code', None, None),
    ('C-211', 'using namespace std', r'\busing\s+namespace\s+(::)?std\s*;', 'all', 'code', None, None),
    ('C-211', 'using namespace outside a test file', r'\busing\s+namespace\b', 'all', 'code', r'literals;|\bstd\s*;',
     r'/tests/|/test_\w+\.cpp$'),
    ('C-211', 'using namespace inside a function, in a test it stands once after the includes', r'^\s+using\s+namespace\b',
     'tests', 'code', r'literals;|\bstd\s*;', None),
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
    ('C-306', 'pointer for a second result',
     r'\*\w+ = nullptr\)|[(,] ?(int|bool|float|double|(std::)?(size_t|u?int\w*_t)) \*\w+[,)]', 'all', 'code', None, None),
    ('C-307', 'empty {} as an argument', r'[(,] ?\{\}\)', 'all', 'code', None, None),
    ('C-307', 'empty {} as a first value', r'^\s+[\w:<>, ]+ [a-z]\w*\{\};', 'all', 'code', r'\bstd::array<', None),
    ('C-307', 'empty result that is not return {};', r'\breturn (""|std::string\(("")?\)|std::\w+(<.*>)?\(\));', 'all',
     'code', None, None),
    ('C-308', 'number, bool, enum or std::string_view by reference',
     r'(\]\(|[(,] ?)[^()]*\bconst (bool|char|int|float|double|(std::)?(size_t|u?int\w*_t|string_view)|([\w:]+::)?\w+Type) &\w+',
     'all', 'code', None, None),
    ('C-402', 'reference member without a reference comment', r'^\s+(const )?[\w:<>]+ &\w+;(?!\s*// reference)',
     'headers', 'line', None, None),
    ('C-403', 'mutable member that is not a mutex', r'\bmutable\b', 'all', 'code', r'mutable std::\w*mutex', None),
    ('C-401', 'member with braces in the initializer list', r'^\s*[:,] (\w+)\{\1\}', 'all', 'code', None, None),
    ('C-405', 'make_unique, make_shared or reset()', r'make_unique|make_shared|\.reset\(\)', 'all', 'code', None, None),
    ('C-505', 'warning switched off in a comment', r'NOLINTNEXTLINE|NOLINTBEGIN|NOLINT\(|cppcheck-suppress', 'all',
     'line', None, None),
    ('C-505', 'NOLINT that stands not behind a macro', r'//\s*NOLINT\b', 'all', 'line', r'^\s*#\s*define\b', None),
    ('C-505', 'formatter switched off', r'clang-format (on|off)\b', 'all', 'line', None, None),
    ('C-601', 'U after a number', r'(?<![\w.])[0-9]+[uU]\b', 'all', 'code', None, None),
    ('C-601', 'lower-case hex digit', r'\b0x[0-9A-Fa-f]*[a-f]', 'all', 'code', None, None),
    ('C-601', 'separator in a number', r"[0-9]'[0-9]", 'all', 'code', None, None),
    ('C-602', 'cast to void', r'static_cast<void>|\(void\)\s*\w', 'all', 'code', None, None),
    ('C-603', 'index++ or index += 1', r'[\w\])](\+\+|--)[;),]|[+-]= 1[;),]', 'all', 'code', None, None),
    ('C-604', 'size compared with zero', r'\.size\(\) (==|!=|>) 0\b', 'all', 'code', None, None),
    ('C-604', 'bool compared with true or false', r'[=!]= (true|false)\b', 'all', 'code', None, None),
    ('C-605', 'C array',
     r'^\s*(?!return\b|delete\b|case\b)((static|const|constexpr) )*[\w:]+(<[^;=]*>)? \w+\[[\w:]*\]( = |;|\{)', 'all',
     'code', None, None),
    ('C-605', 'C array as a parameter', r'[(,] ?(const )?[\w:]+ \w+\[\w*\][,)]', 'all', 'code', r'\bargv\[\]', None),
    ('C-607', 'two declarations in one',
     r'^\s+((const|static|constexpr) )*(?!return\b|case\b|using\b)[\w:]+(<[^;()]*>)? '
     r'[&*]?\w+( = [^][,(){};]+)?, [&*]?\w+( = [^][,(){};]+)?[,;]',
     'all', 'code', None, None),
    ('C-607', 'first value of a number or a text in braces',
     r'^\s*((const|static|constexpr) )*(bool|char|int|float|double|(std::)?(size_t|u?int\w*_t|string|string_view)) \w+\{',
     'all', 'code', None, None),
    ('C-608', 'cast that looks like a call',
     r'(?<![\w:<>.])(?<!operator )((std::)?(size_t|u?int\d+_t)|bool|char|int|float|double)\((?!\))', 'all', 'code', None,
     None),
    ('C-702', 'lambda that captures everything', r'\[(=|&)\]|\[(=|&),', 'all', 'code', None, None),
    ('C-704', 'auto as a parameter of a lambda', r'\]\([^)]*\bauto\b', 'all', 'code', None, None),
    ('C-706', 'do or goto', r'^\s*do \{|\bgoto\b', 'all', 'code', None, None),
    ('C-706', 'loop without a body', r'^\s*(while|for) \(.*\);$|^\s*;$', 'all', 'code', None, None),
    ('C-703', 'own minimum or maximum', r'(\w+) [<>]=? (\w+) \? (\1 : \2|\2 : \1)', 'all', 'code', None, None),
    ('C-704', 'auto outside a lambda and a structured binding', r'\bauto\b', 'all', 'code',
     r'auto \w+ =( \[|$)|\bauto &?\[', None),
    ('C-705', 'search result checked with ?:', r'[=!]= [^;]*c?end\(\)\)? \?', 'all', 'code', None, None),
    ('C-801', 'abbreviated name',
     r'(?<![.>])\b(msg|buf|len|idx|cnt|ptr|tmp|str|it|res|ret)([A-Z]\w*)?\b|[a-z](Msg|Buf|Len|Idx|Cnt|Ptr|Tmp|Str)\b|\bm_\w',
     'all', 'code', None, None),
    ('C-801', 'text of a value, a number in the form of a text is levelAsString',
     r'\bstd::string &?[a-z]\w*(Text|String)\b(?<!AsText)(?<!AsString)(?!\()', 'all', 'code', None, None),
    ('C-801', 'acronym in a second form',
     r'(?<=[a-z])(Crc|Http|Usb|Html|Xml|Tcp|Udp)(?![a-z])|(?<=[a-z])(UUID|JSON|URL|ID)\b|\bget(UUID|JSON|URL|ID)\b', 'all',
     'code', r'^\s*#', None),
    ('C-801', 'lock with another name, a std::lock_guard is called guard and a std::unique_lock lock',
     r'\bstd::(lock_guard|unique_lock)<[^;()]*> \w+[({;]', 'all', 'code',
     r'\bstd::lock_guard<[^;()]*> guard[({;]|\bstd::unique_lock<[^;()]*> lock[({;]', None),
    ('C-802', 'MAX or MIN in a name',
     r'\b(MAX|MIN)_|(?<!INT)(?<!SIZE)(?<!CHAR)(?<!LONG)_(MAX|MIN)\b|\b(max|min)[A-Z]|[a-z](Max|Min)(?![a-z])', 'all',
     'code', None, None),
    ('C-803', 'unit in a name', r'\b[a-z]\w*(Ms|Msec|Millis)\b(?!\()|\b[A-Z][A-Z0-9_]*_MS\b', 'all', 'code', None,
     None),
    ('C-803', 'unit in a name', r'\b[a-z]\w*(Seconds|Minutes|Hours|Litres|Bytes)\b(?!\()', 'all', 'code', None, None),
    ('C-803', 'time constant that ends in something else than _PERIOD_MSEC, _TIMEOUT_MSEC or _DELAY_MSEC',
     r'\b[A-Z][A-Z0-9_]*_MSEC\b', 'all', 'code', r'\b([A-Z][A-Z0-9]*_)*(PERIOD|TIMEOUT|DELAY)_MSEC\b', None),
    ('C-803', 'time as a number', r'\b(int|u?int[0-9]+_t|size_t|double|float) \w*(TIMEOUT|PERIOD|DELAY|Timeout)\b',
     'all', 'code', None, None),
    ('C-804', 'question to an object with is, has or can', r'\bbool (is|has|can)[A-Z]\w*\([^)]*\) const', 'all', 'code',
     None, None),
    ('C-804', 'bool value that is no adjective', r'\bbool (is|has|can|was|should)[A-Z]\w*(?!\w|\()|\bbool \w+Flag\b', 'all',
     'code', None, None),
    ('C-804', 'has in the name of a function that tests its argument', r'\b(bool|auto) has[A-Z]\w*(\(| = )', 'all', 'code',
     r'\) const', None),
    ('C-805', 'lookup with find or By', r'(?<!std::)\bfind[A-Z]\w*\(|\b[a-z]\w*By[A-Z]\w*\(', 'all', 'code', None, None),
    ('C-805', 'lookup that ends in Of or For, it names its key: getItemWithName(name)', r'\bget[A-Z]\w*[a-z](Of|For)\(', 'all', 'code', None,
     None),
    ('C-805', 'lookup that does not name its key, it is getItemWithName(name)',
     r'\bget(?!\w*With[A-Z])\w*\(((const )?std::string(_view)? )?&?(name|title|key|id|direction|[a-z]\w*(Name|Title|Key|Id))\)', 'all', 'code',
     r'^\s*(?!return\b)\w+\(|[.>=(!] ?get\w*\(', None),
    ('C-806', 'unsigned, long or short', r'\b(unsigned|long|short)\b', 'all', 'code', None, None),
    ('C-806', 'size_t without std::', r'(?<![\w:])size_t\b', 'all', 'code', None, None),
    ('C-807', 'name with the letter A or B', r'\b[a-z][a-zA-Z]*[a-z][AB]\b', 'all', 'code', None, None),
    ('C-807', 'name with a number at its end', r'\b[a-z][a-zA-Z]*[a-z]\d+\b', 'all', 'code',
     r'^\s*#|\b(utf|sha|base|ipv|x)\d+\b', None),
    ('C-809', 'number of things that does not end in Count', r'\b(numberOf|num|nof)[A-Z]\w*', 'all', 'code', None, None),
    ('C-810', 'function that only gives a value, it is called getX',
     r'^\s+\[\[nodiscard\]\] (virtual |static )?[^=(]*[ &*](?!get[A-Z]|operator)\w+\(\) const\b|'
     r'^(static |\[\[nodiscard\]\] )+std::string(_view)? (?!(get|create|join|read)[A-Z])\w+\(\)|'
     r'^(static |\[\[nodiscard\]\] )+(int|double|float|(std::)?(size_t|u?int\w*_t)) (?!(get|read|calculate|add|print|process|remove|run|send|take|write)[A-Z])\w+\(', 'all', 'code', None, None),
    ('C-810', 'word that says nothing about the work', r'(?<![.>:\w])(update|do|handle|perform|manage)([A-Z]\w*)?\(', 'all',
     'code', None, None),
    ('C-901', 'static constexpr in a header', r'^static constexpr', 'headers', 'code', None, None),
    ('C-902', 'constant of a source that is not static constexpr PascalCase',
     r'^(static )?(constexpr|const) [^(]*(=|\{|;$)', 'sources', 'code',
     r'^static (constexpr|const) [\w:<>, ]+ [A-Z][a-z]\w*( =|\{)', None),
    ('C-901', 'constant of a class that is not in PascalCase',
     r'^ {4}static constexpr [^(=]*?\b(\w*_\w*|[a-z]\w*|[A-Z]{2,})( =|\{)', 'headers', 'code', None, None),
    ('C-902', 'constant of a function that is not static constexpr camelCase',
     r'^\s{4,}constexpr [^(]*( =|\{)|^\s+(static )?(constexpr|const) [^(=]*\b[A-Z][A-Z0-9_]+( =|\{)', 'sources', 'code',
     None, None),
    ('C-903', 'enum without class or type', r'\benum\b', 'all', 'code', r'enum class \w+ : u?int\d+_t', None),
    ('C-904', 'exception', r'\bthrow\b|\btry\b|\bcatch \(', 'all', 'code', None, None),
    ('C-905', 'printf', r'\b[fsv]?n?printf\(|\bputs\(', 'all', 'code', None, None),
    ('C-906', 'random numbers without a fixed seed', r'random_device|\bs?rand\(', 'all', 'code', None, None),
    ('C-911', 'constant with #define', r'^\s*#\s*define \w+(\([^)]*\))? +[^\s/]', 'all', 'line', r'// NOLINT$', None),
    ('C-913', 'const char * as a result', r'\bconst char \*\w+\((?!\w+\))', 'all', 'code', None, None),
    ('T-101', 'Catch2 header other than catch_all.hpp', r'#include <catch2/', 'tests', 'line', r'catch_all\.hpp', None),
    ('T-103', 'test name in lower case', r'TEST_CASE(_METHOD)?\([^"]*"[a-z]|^\s+"[a-z][^"]*",$', 'tests', 'line', None,
     None),
    ('T-103', 'test name with a full stop', r'TEST_CASE(_METHOD)?\([^"]*"[^"]*\.",|^\s+"[A-Z][^"]*\.",$', 'tests', 'line',
     None, None),
    ('T-103', 'tags that are not [Class][testSubject]', r'"\[[^"]*\]"\)', 'tests', 'line',
     r'"\[[A-Z]\w*\]\[test[A-Z]\w*\]"\)', None),
    ('T-103', 'class that is no fixture and no double', r'^class (?!(Generic)?Test[A-Z]|Mock[A-Z])', 'tests', 'code', None, None),
    ('T-104', 'assertion other than REQUIRE and REQUIRE_FALSE', r'\b(CHECK\w*|REQUIRE_(?!FALSE\b)\w+)\(', 'tests', 'code',
     None, None),
    ('T-104', 'REQUIRE with ! or !=', r'REQUIRE\((!|[^;]*!=)', 'tests', 'code', None, None),
    ('T-105', 'GENERATE', r'\bGENERATE\w*\(', 'tests', 'code', None, None),
    ('T-106', 'size compared with a plain number', r'\.size\(\) == [0-9]+\)', 'tests', 'code', None, None),
    ('T-111', 'element of a list without at()', r'\w\[\w+\]', 'tests', 'code', None, None),
    ('T-113', 'tested value on the right',
     r'REQUIRE(_FALSE)?\((-?[0-9][\w.]*|"[^"]*"|true|false|nullptr|[\w:]+Type::[A-Z_0-9]+|static_cast<[^>]*>\([0-9]+\)) ==',
     'tests', 'code', None, None),
    ('T-113', 'decimal number between limits, it is compared with Catch::Approx',
     r'REQUIRE(_FALSE)?\(.* [<>]=? -?[0-9]+\.[0-9]+\)', 'tests', 'code', None, None),
    ('T-108', 'sleep in a test', r'\b(sleep_for|sleep_until|sleep|usleep)\(', 'tests', 'code', None, None),
)

# rules that the functions below check
FUNCTION_RULES = ('C-101', 'C-102', 'C-201', 'C-202', 'C-203', 'C-204', 'C-205', 'C-206', 'C-207', 'C-209', 'C-210',
                  'C-216', 'C-303', 'C-308', 'C-401', 'C-402', 'C-410', 'C-413', 'C-501', 'C-502', 'C-503', 'C-504', 'C-506', 'C-507', 'C-510',
                  'C-511', 'C-512', 'C-513', 'C-612', 'C-808', 'C-909', 'D-110', 'T-102', 'T-107')

RULES = FUNCTION_RULES + tuple(sorted(set(idiom[0] for idiom in IDIOMS) - set(FUNCTION_RULES)))

# folder of the lectures, the name of a project in it starts with the number of the lecture: three digits, a word or a few
LECTURE_FOLDER = 'lectures'
LECTURE_NAME = re.compile(r'^[0-9]{3}_[a-z][a-z0-9_]{0,20}$')

# local value that nobody can change and whose type can be constexpr: a number, a bool, a character, an enum, a C array or a std::array
FIXED_VALUE = re.compile(r'(?m)^ {4,}(?:static )?const (?:bool|char|int|float|double|(?:std::)?(?:size_t|u?int\w*_t)|(?:\w+::)*\w+Type|std::array<[^;=]*>) '
                         r'(\w+)(?:\[[^;=]*\])?(?: = |\{|\()([^;]*);')

# lecture that teaches constexpr, the programs of the lectures before it are free
CONSTEXPR_LECTURE = 28

# converter of an enum, its switch or its chain of if needs no comments
CONVERTER = re.compile(r'\b(from|to)[A-Z]\w*Type\(')

# declaration that may stand in the block of the result
CONSTANT = re.compile(r'^\s*(static )?(constexpr|const) ')

# functions that do something, a caller may ignore their result; every other one only answers
ACTION = re.compile(r'^(add|append|apply|change|clean|clear|close|connect|copy|delete|deposit|drop|execute|fill|go|insert|load|'
                    r'lock|mark|move|notify|open|pop|print|process|push|put|read|receive|refill|refuse|remove|rename|replace|'
                    r'reset|run|save|send|set|show|start|stop|store|swap|take|transfer|try|undo|unlock|use|wait|withdraw|'
                    r'write)(?![a-z])')

# first words of a comment that says how an object is made and not what it is
MAKING = re.compile(r'^\s*\* (Create|Construct|Start|Make|Initialize|Build)s?\b')

# result that says that a check has failed, 1 is the one of main
FAILURE = re.compile(r'^\s*return (false|\{\}|std::nullopt|nullptr|1);$')

# question to a value that has just been made: is it there at all
FIRST_QUESTION = re.compile(r'^\s*if \((?:!(\w+)(?:\.has_value\(\))?|(\w+) == (?:nullptr|[\w:>.-]+(?:end\(\)|::npos)))\) \{$')

# comment behind a member that says nothing without the name of the member: one word, a first word such as of, or when it is made
FRAGMENT = re.compile(r'^(\S+|(of|in|for|from|with|by|how) .*|(new|one|a new one) (for|of) (each|one|every) test|one \w+|nothing .*)$')

# parameter that is the key of a lookup, and a number, which is a key only beside a list or in a class
KEY = re.compile(r'^(name|title|key|id|direction|customer|owner|[a-z]\w*(Name|Title|Key|Id))$')
NUMBER_KEY = re.compile(r'^(number|[a-z]\w*Number)$')

# functions that turn an enum into something else, for them it is no key
ENUM_FUNCTION = re.compile(r'\bget\w*(Text|Word|Next)\(')

# what a program names when it needs a header of the library, a header that is not in the table is not checked
LIBRARY_NAMES = {
    'algorithm': r'\bstd::(sort|find|find_if|any_of|all_of|none_of|for_each|count_if|count|max|min|clamp|transform|remove|remove_if|copy|copy_if|'
                 r'max_element|min_element|reverse|lower_bound)\b',
    'array': r'\bstd::array\b', 'chrono': r'\bchrono\b', 'condition_variable': r'\bstd::condition_variable\b', 'cstddef': r'\bstd::size_t\b',
    'cstdint': r'\bu?int(8|16|32|64|max)_t\b', 'filesystem': r'\bfilesystem\b', 'fstream': r'\bstd::[io]?fstream\b',
    'functional': r'\bstd::(function|hash)\b', 'iomanip': r'\bstd::(set\w+|put_time|quoted)\(', 'iostream': r'\bstd::(cout|cin|cerr|clog)\b',
    'istream': r'\bstd::(istream|getline|ws)\b', 'map': r'\bstd::map\b', 'memory': r'\bstd::(\w+_ptr|make_unique|make_shared)\b',
    'mutex': r'\bstd::(\w*mutex|\w+_lock|lock_guard)\b', 'numeric': r'\bstd::(accumulate|iota)\b', 'optional': r'\bstd::(optional|nullopt)\b',
    'ostream': r'\bstd::ostream\b', 'queue': r'\bstd::queue\b', 'set': r'\bstd::set\b', 'sstream': r'\bstd::[io]?stringstream\b',
    'string': r'\bstd::(string|to_string|getline|sto\w+)\b', 'string_view': r'\bstd::string_view\b', 'thread': r'\bstd::(thread|this_thread)\b',
    'utility': r'\bstd::(move|pair|swap)\b', 'variant': r'\bstd::(variant|visit|get_if|holds_alternative)\b', 'vector': r'\bstd::vector\b'}

# headings of the README.md of a project
README_HEADINGS = ('## Build', '## Run', '## Output')

# most lines with text in a README.md, and the most when the output of the program is a long one and stands whole
README_LINES, LONG_README_LINES, LONG_OUTPUT = 20, 30, 10

# opening line of a class or struct
RECORD_OPENING = re.compile(r'^(class|struct) \w+')

# data member with a first value in the class
MEMBER_INITIALIZER = re.compile(r'^\s+(?=\S)(?!(using|static|friend)\b)[^()=]*[\w>\]](\{[^{}()]*\}| = [^;]*);\s*$')

# first line of a member that gets its first value in the class over several lines
OPEN_INITIALIZER = re.compile(r'^    (?!(using|static|friend)\b)[\w:<>,&* ]+ \w+( = |\{|\()[^;)}]*$')

# number, bool, character or enum in a struct without a first value
EMPTY_FIELD = re.compile(r'^    (const )?(bool|char|int|float|double|(std::)?(size_t|u?int\w*_t)|([\w:]+::)?\w+Type) \w+;')

# start of a function on the outer level, its name and the opening bracket
FUNCTION = re.compile(r'^(    )?(?! )(\[\[nodiscard\]\] )?(?!(return|using|typedef|namespace|throw|new|delete|else|static_assert)\b)'
                      r'(?P<result>[\w:<>, ]+[ &*]+)?(?P<name>(\w+::)*~?(operator[^\w\s(]+|\w+))\((?=.)')

# types of the library that are passed by value, every other one is passed as a const reference
SMALL_LIBRARY_TYPE = re.compile(r'^(const )?std::(size_t|u?int\w*_t|string_view|initializer_list|byte|chrono)\b')

# name with _ between its words, but not a member of the library, a namespace or a type that ends in _t
SNAKE_NAME = re.compile(r'(?<![\w:.>])(?!(static|dynamic|const|reinterpret)_cast\b|static_assert\b)[a-z][a-z0-9]*(_[a-z0-9]+)+\b'
                        r'(?<!_t)(?!\s*::)')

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


def is_source(path):
    """Tell whether a file is a C++ file of the course and not one of Catch2."""
    return path.endswith(('.h', '.cpp')) and not os.path.basename(path).startswith('catch_amalgamated')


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


def split_project(root, path):
    """Return the name of the project, as its CMakeLists.txt gives it, and the path inside the project.

    The folder has the number and the subject of the lecture, the project the name of the program."""
    parts = path.split('/')
    if len(parts) < 3:
        return '', ''
    cmake = os.path.join(root, *parts[:2], 'CMakeLists.txt')
    if os.path.isfile(cmake):
        with open(cmake, encoding='utf-8', errors='replace') as file:
            match = re.search(r'(?m)^project\((\w+)', file.read())
        if match:
            return match.group(1), '/'.join(parts[2:])
    return re.sub(r'^[0-9]+_', '', parts[1]), '/'.join(parts[2:])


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


def check_file(root, source, add):
    """Check the rules about names, guard, namespace and the first lines of a file."""
    project, inner = split_project(root, source.relative_path)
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
    if folder.split('/')[0] == 'tests':
        if not re.match(r'^test_([A-Z][A-Za-z0-9]*|main)$', stem):
            add(1, 'C-203', 'test file is not named test_Name.cpp')
    elif is_library or is_header:
        if not re.match(r'^[A-Z][A-Za-z0-9]*$', stem):
            add(1, 'C-203', 'file name is not in PascalCase')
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
    elif folder == '' and os.path.isfile(os.path.join(root, os.path.dirname(source.relative_path), stem + '.h')):
        # a source that lies flat beside main.cpp
        if source.lines[:2] != ['#include "%s.h"' % stem, '']:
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
        if match is None:
            continue
        header = os.path.normpath(os.path.join(folder, match.group(1)))
        if not os.path.isfile(header):
            add(number, 'C-207', 'own header without its relative path')
        elif '/include/' in header[len(project) - 1:] and 'include/' not in match.group(1):
            add(number, 'C-207', 'own header without include/ in its path')
        elif not header.startswith(project):
            add(number, 'C-201', 'header of another project')


def check_include_groups(source, add):
    """Check that the standard library, the other libraries and the own headers follow each other, each as one sorted group."""

    # a source starts with its own header, also where it lies flat beside main.cpp
    stem = os.path.splitext(os.path.basename(source.relative_path))[0]
    is_own_first = source.get_line(1).startswith('#include "') and (
        '/src/' in source.relative_path or source.get_line(1) == '#include "%s.h"' % stem)
    groups, previous_line = [], ''
    for number, line in enumerate(source.lines, 1):
        if re.match(r'^\s*#\s*(if|ifdef)\b', line):
            break
        match = re.match(r'^#include ([<"].*[>"])', line)
        if match and not (is_own_first and number == 1):
            kind = 2 if match.group(1)[0] == '"' else 1 if '/' in match.group(1) else 0
            if not previous_line.startswith('#include ') or not groups:
                groups.append([])
            groups[-1].append((number, kind, match.group(1)))
        previous_line = line
    highest = -1
    for group in groups:
        kinds = [kind for _, kind, _ in group]
        if len(set(kinds)) > 1:
            add(group[0][0], 'C-206', 'no blank line between two kinds of headers')
        elif kinds[0] <= highest:
            add(group[0][0], 'C-206', 'the order is standard library, other libraries, own headers, each as one group')
        elif [name for _, _, name in group] != sorted(name for _, _, name in group):
            add(group[0][0], 'C-206', 'the group is not sorted')
        highest = max([highest] + kinds)


def split_parameters(text):
    """Return the parameters of a function without their default values, a comma inside of <> or () separates nothing."""
    parameters, depth = [''], 0
    for character in text:
        depth += {'<': 1, '(': 1, '{': 1, '>': -1, ')': -1, '}': -1}.get(character, 0)
        if character == ',' and depth == 0:
            parameters.append('')
        else:
            parameters[-1] += character
    parameters = [re.sub(r'\s+', ' ', parameter.split(' = ')[0]).strip() for parameter in parameters]
    return [parameter for parameter in parameters if parameter not in ('', 'void')]


def check_signatures(source, add):
    """Check the parameters of the functions, and [[nodiscard]] at the functions that a program declares."""
    is_header, is_in_class = source.relative_path.endswith('.h'), False
    for number, line in enumerate(source.code_lines, 1):
        if re.match(r'^(class|struct) \w+[^;]*$', line):
            is_in_class = True
        elif line.startswith('}'):
            is_in_class = False
        match = FUNCTION.match(line)
        if match is None or bool(match.group(1)) != is_in_class or match.group('name').isupper():
            continue

        # up to the bracket that closes the parameters, then what follows them
        text, index = '\n'.join(source.code_lines[number - 1:]), match.end()
        depth, start = 1, index
        while depth > 0 and index < len(text):
            depth += {'(': 1, ')': -1}.get(text[index], 0)
            index += 1
        rest = re.match(r'[^;{:]*', text[index:]).group(0)
        is_declaration = text[index + len(rest):index + len(rest) + 1] == ';'
        name = match.group('name')
        if name == 'main':
            continue
        if (is_declaration and not is_header and not is_in_class and match.group(2) is None and '=' not in rest
                and not ACTION.match(name) and re.match(r'(?!(void|std::ostream &)$)[\w:<>, ]+[&*]*$', (match.group('result') or 'void').strip())
                and not re.match(r'(from|to)[A-Z]\w*Type$', name)):
            add(number, 'C-303', 'function with a result without [[nodiscard]]')
        for parameter in split_parameters(text[start:index - 1]):
            place = number + text[start - 1:].split(parameter.split(' ')[-1])[0].count('\n')
            plain = re.sub(r'\[\[\w+\]\] ', '', parameter)
            while re.search(r'<[^<>]*>', plain):
                plain = re.sub(r'<[^<>]*>', '', plain)
            if re.match(r'^(const )?[\w:]+( [&*]+)?$', plain) and not re.match(r'\s*(noexcept )?= delete', rest):
                add(place, 'C-308', 'parameter without a name')
            if '&' in parameter or '*' in parameter or '[' in parameter:
                continue

            # an owner that is given away is moved on, so it is neither const nor a reference
            if parameter.startswith('std::unique_ptr<'):
                continue
            is_const = plain.startswith('const ')
            if is_declaration and is_const:
                add(place, 'C-308', 'const at a value parameter of a declaration')
            elif not is_declaration and not is_const:
                add(place, 'C-308', 'value parameter without const in the definition')
            if re.match(r'^(const )?std::', parameter) and not SMALL_LIBRARY_TYPE.match(parameter):
                add(place, 'C-308', 'text or list that is copied, it is a const reference')


def check_lookups(source, add):
    """Check that a lookup names its key, which is its last parameter: a name, or a number beside a list or in a class."""
    text, is_test = '\n'.join(source.code_lines), is_in_scope(source.relative_path, 'tests')
    for match in re.finditer(r'(?m)^( *)[^\n=;(]*\bget(?!\w*With[A-Z])[A-Z]\w*\(([^()]*)\)', text):
        parameters = split_parameters(match.group(2))
        key = re.match(r'^.*[^,] [&*]?(\w+)$', parameters[-1]) if parameters else None
        is_member = match.group(1) != '' or '::get' in match.group(0)
        is_beside = is_member and not is_test or len(parameters) > 1
        is_enum = (key is not None and not ENUM_FUNCTION.search(match.group(0))
                   and re.match(r'^(const )?(\w+::)*[A-Z]\w*Type \w+$', parameters[-1]) is not None)
        if key and (KEY.match(key.group(1)) or is_beside and (is_enum or NUMBER_KEY.match(key.group(1)))):
            number = text.count('\n', 0, match.start()) + 1
            add(number, 'C-805', 'lookup that does not name its key, it is getItemWithName(name)')


def check_answer_comments(source, add):
    """Check that the comment of a function that only answers begins with Get, also Get whether for a bool."""
    for number, line in enumerate(source.code_lines, 1):
        if not re.match(r'^( {4})?(\[\[nodiscard\]\] |static |virtual )*[^=(]*[ &*](get|is)[A-Z]\w*\([^{]*$', line) or 'return ' in line:
            continue
        if source.get_line(number - 1).strip() != '*/':
            continue
        start = next((row for row in range(number - 1, 0, -1) if source.get_line(row).strip() == '/*'), 0)
        if start and not re.match(r'^\s*\* Get ', source.get_line(start + 1)):
            add(start + 1, 'C-507', 'the comment of a function that only answers begins with Get, or with Get whether')


def check_start_values(source, add):
    """Check that std::accumulate starts with a value of the type of its result: with 0 the sum of decimal numbers loses what stands behind the point."""
    text, functions = '\n'.join(source.code_lines), list_functions(source)
    for match in re.finditer(r'\bstd::accumulate\(', text):
        index, depth = match.end(), 1
        while depth > 0 and index < len(text):
            depth += {'(': 1, '[': 1, '{': 1, ')': -1, ']': -1, '}': -1}.get(text[index], 0)
            index += 1
        arguments = re.sub(r'\s+', ' ', text[match.end():index - 1])
        parts, depth = [''], 0
        for character in arguments:
            depth += {'(': 1, '[': 1, '{': 1, ')': -1, ']': -1, '}': -1}.get(character, 0)
            if character == ',' and depth == 0:
                parts.append('')
            else:
                parts[-1] += character
        if len(parts) < 3 or not re.match(r'^-?[0-9]+$', parts[2].strip()):
            continue

        # the type of the sum: what the lambda takes, what the statement keeps or what the function gives
        number = text.count('\n', 0, match.start()) + 1
        statement = text[max(text.rfind(sign, 0, match.start()) for sign in (';', '{', '}')) + 1:match.start()]
        types = [statement]
        if len(parts) > 3:
            stored = re.search(r'\bauto %s = (\[[^\]]*\]\([^,)]*)' % re.escape(parts[3].strip()), text)
            types.append(stored.group(1) if stored else parts[3].partition(',')[0])
        if re.search(r'\breturn\s*$', statement):
            types += [head.partition('(')[0] for head, first, last, _ in functions if first <= number < last]
        if any(re.search(r'\b(double|float|size_t|u?int64_t)\b', one) for one in types):
            add(number, 'C-702', 'the start value of std::accumulate has another type than its result, a double starts with 0.0')


def check_unused_includes(root, source, add):
    """Check that a file names something of each header that it includes.

    The own header of a source and of a test belongs to it. A constant that only the comment of a function names counts too."""
    code, text = ('\n'.join(line for line in lines if not line.startswith('#include')) for lines in (source.code_lines, source.lines))
    stem = re.sub(r'^test_', '', os.path.splitext(os.path.basename(source.relative_path))[0])
    for number, line in enumerate(source.lines, 1):
        match = re.match(r'^#include (?:<(\w+)>|"([^"]+)")', line)
        if match is None or match.group(2) and os.path.basename(match.group(2)) == stem + '.h':
            continue
        if match.group(1):
            pattern = LIBRARY_NAMES.get(match.group(1))
            pattern = pattern.replace('std::', '') if pattern and 'using namespace std;' in code else pattern
        else:
            header = os.path.join(root, os.path.dirname(source.relative_path), match.group(2))
            pattern = r'\b(%s)\b' % '|'.join(list_names(header)) if os.path.isfile(header) else None
        if pattern and not re.search(pattern, code if match.group(1) else text):
            add(number, 'D-110', 'include that nobody uses')


def list_names(header):
    """Return the names that a header gives to others: its namespace, types, functions, constants, aliases and macros."""
    with open(header, encoding='utf-8', errors='replace') as file:
        code = scan_source(file.read())[0]
    names = re.findall(r'(?m)^(?:enum class|class|struct|using|namespace|#define) (?:\w+::)*(\w+)', code)
    names += re.findall(r'(?m)^[^\s#}][^=(\n]*\b(\w+)(?:\(| = |\{|;)', code)
    return sorted(set(names)) or [os.path.splitext(os.path.basename(header))[0]]


def list_functions(source):
    """Return the functions with a body as (head, line after the brace, line of the closing brace, indentation).

    The functions of a class count too, a test does because its body follows the same rules."""
    functions, opened = [], {}
    for number, line in enumerate(source.code_lines, 1):
        match = re.match(r'^( {4})?([{}])', line)
        if match is None:
            continue
        indentation = match.group(1) or ''
        if line.rstrip() == indentation + '{':
            head = next((text for text in reversed(source.code_lines[:number - 1])
                         if re.match(r'^%s[\w\[~]' % indentation, text)), '')
            is_body = not re.match(r'^\s*(class|struct|enum|union|namespace|public|protected|private)\b', head)
            opened[indentation] = (head, number + 1) if is_body and not (indentation and '' in opened) else None
        elif match.group(2) == '}' and opened.get(indentation):
            functions.append(opened.pop(indentation) + (number, indentation))
        if opened.get(indentation, True) is None:
            del opened[indentation]
    return functions


def check_blocks(source, add):
    """Check that the blocks of a function start with a comment, and that its result stands in a block of its own.

    One statement needs no comment, only a getter says what it gives. A test of one block has its name, and the converter of
    an enum has no comments inside."""
    for head, first_line, end, indentation in list_functions(source):
        is_test = re.match(r'^(TEST_CASE\w*|SCENARIO)\(', head) is not None
        has_blocks = any(source.get_line(number) == '' for number in range(first_line, end))
        if not indentation and not CONVERTER.search(head) and (has_blocks or not is_test):
            is_getter = re.search(r'::get[A-Z]\w*\([^()]*\)( const)?( final)?$', head.rstrip()) is not None
            check_block_starts(source, first_line, end, is_getter, add)
        if not is_test and not CONVERTER.search(head):
            check_result(source, head, first_line, end, indentation + ' ' * 4, has_blocks, add)


def check_result(source, head, first_line, end, indentation, has_blocks, add):
    """Check that the result of a function stands in a last block of its own, under a comment.

    Only constants may stand in the same block, a statement that does something may not."""
    starts = [number for number in range(first_line, end)
              if re.match(r'^%s[^\s})]' % indentation, source.get_code_line(number))]
    last = starts[-1] if starts else first_line
    if len(starts) < 2 or not re.match(r'^\s*return [^;]', source.get_code_line(last)):
        return
    if re.search(r'\bmain\(', head) and re.match(r'^\s*return [01];', source.get_code_line(last)):
        return
    first = last
    while first > first_line and source.get_line(first - 1) != '':
        first -= 1
    if not all(CONSTANT.match(source.get_code_line(number)) for number in starts if first <= number < last):
        add(last, 'C-510', 'the result does not stand in a block of its own')
    elif has_blocks and not source.get_line(first).lstrip().startswith('//'):
        add(last, 'C-510', 'the block of the result has no comment')


def check_branches(source, add):
    """Check that a branch with a comment of its own starts on a new line, below this comment."""
    for number, line in enumerate(source.code_lines, 1):
        match = re.match(r'^(\s*)(\} else\b.*|if \(.*)\{$', line.rstrip())
        if match is None:
            continue
        if source.get_line(number).rstrip() != line.rstrip() and '//' in source.get_line(number)[len(line.rstrip()):]:
            add(number, 'C-512', 'comment behind the start of a branch')
        is_commented = source.get_line(number + 1).lstrip().startswith('//')
        is_free = match.group(2).startswith('}') or not source.get_line(number - 1).lstrip().startswith('//')
        end = next((row for row in range(number + 1, len(source.lines) + 1)
                    if source.get_code_line(row).startswith(match.group(1) + '}')), number)
        if is_commented and is_free and all(source.get_line(row) != '' for row in range(number, end)):
            add(number, 'C-512', 'the comment of a branch stands inside of it')


def check_requirements(source, add):
    """Check the words above a check that ends a function, and that a value stands in one block with its first question.

    A function such as isLeapYear gives an answer and no failure, so its words are free."""
    for head, first_line, end, _ in list_functions(source):
        is_free = CONVERTER.search(head) or re.search(r'\bis[A-Z]\w*\(', head)
        for number in range(first_line, end):
            match = re.match(r'^(\s*)if \(', source.get_code_line(number))
            if match is None:
                continue
            start = number
            while start > first_line and re.match(r'^\s*[^\s/]', source.get_line(start - 1)) and source.get_line(start - 1)[-1] not in '{}':
                start -= 1
            comment = source.get_line(start - 1).strip()
            if not comment.startswith('//'):
                continue

            # the last line of the branch decides whether it is a check
            closing = next((row for row in range(number + 1, end) if source.get_code_line(row).startswith(match.group(1) + '}')), end)
            if (not is_free and FAILURE.match(source.get_code_line(closing - 1))
                    and not re.match(r'^// (check |.*\bmust\b)', comment)):
                add(start - 1, 'C-513', 'a check says what must be true: // name must not be empty')

            # the value was made in the block above and has no other use there
            question = FIRST_QUESTION.match(source.get_code_line(number))
            if question and start == number and source.get_line(number - 2) == '':
                row = number - 3
                while row > first_line and re.match(r'^%s\s' % match.group(1), source.get_code_line(row)):
                    row -= 1
                name = question.group(1) or question.group(2)
                if re.match(r'^\s*(?!return\b)[\w:<>, ]+[ &*]%s( = |\(|$|;)' % name, source.get_code_line(row)):
                    add(number, 'C-612', '%s and its check are not in one block' % name)


def check_trailing_comments(source, add):
    """Check that behind the code stand comments only for members, constants, values of an enum and rows of a table."""
    for _, first_line, end, _ in list_functions(source):
        for number in range(first_line, end):
            code = source.get_code_line(number).rstrip()
            rest = source.get_line(number)[len(code):].strip()
            if (code.endswith((';', '{', '}')) and rest.startswith('//') and not DIRECTIVE_COMMENT.match(rest[2:])
                    and not re.match(r'^\s*((static )?constexpr |\{.*\}$)', code) and not check_is_branch(code)):
                add(number, 'C-511', 'comment behind a statement')


def check_is_branch(code):
    """Tell whether a line opens a branch, C-512 looks at its comment."""
    return re.match(r'^\s*(\} else\b|if \()', code) is not None


def check_constant_comments(source, add):
    """Check that every constant outside a function has its comment behind it, a long one above it."""
    is_in_class = False
    for number, line in enumerate(source.code_lines, 1):
        if re.match(r'^(class|struct)\b', line) or line.startswith('}'):
            is_in_class = not line.startswith('}')
        start = r'^ {4}static ' if is_in_class else r'^(static )?'
        if not re.match(start + r'(constexpr|const) [^(]*(=|\{)', line) or '//' in source.get_line(number):
            continue
        is_long = not line.rstrip().endswith(';')
        if not is_long or not source.get_line(number - 1).lstrip().startswith(('//', '*/')):
            add(number, 'C-909', 'constant without a comment behind it')


def check_fixed_values(source, add):
    """Check that a local value which is known when the program is built is static constexpr, and not only const."""
    lecture = re.match(r'^%s/([0-9]{3})_' % LECTURE_FOLDER, source.relative_path)
    if not source.relative_path.endswith('.cpp') or lecture and int(lecture.group(1)) < CONSTEXPR_LECTURE:
        return
    code = '\n'.join(source.code_lines)
    constants = set(re.findall(r'\bconstexpr [^;=({]*?\b(\w+)(?:\[[^;=]*\])?(?: = |\{|\()', code))
    for match in FIXED_VALUE.finditer(code):
        # a member of a struct can get another value in the braces of an object, and a lambda cannot copy a static value
        start = re.findall(r'(?m)^\w.*', code[:match.start()])[-1:]
        is_member = re.match(r'^ {4}\S', match.group(0)) and re.match(r'^(struct|class)\b', ''.join(start))
        if is_member or re.search(r'\[([^\]\n]*, )?%s(, [^\]\n]*)?\]\s*[({]' % match.group(1), code[match.end():]):
            continue

        # literals, constants and values of an enum are known, every other name is not
        words = re.findall(r'(?<![\w.])[A-Za-z_][\w:]*', re.sub(r'\bstatic_cast<[^>]*>', '', match.group(2)))
        if all(word in ('true', 'false') or word.split('::')[-1] in constants or re.match(r'^(\w+::)+[A-Z][A-Z0-9_]*$', word) for word in words):
            add(code.count('\n', 0, match.start()) + 1, 'C-902', 'the value of %s is known when the program is built, so it is static constexpr' % match.group(1))


def check_type_comments(source, add):
    """Check that a struct and an enum have a block comment, and that a class has its comment above the first constructor."""
    for number, line in enumerate(source.code_lines, 1):
        match = re.match(r'^(class|struct|enum class) \w+[^;]*$', line)
        if match is None:
            continue
        above = source.get_line(number - 1).strip()
        if match.group(1) != 'class':
            if above != '*/':
                add(number, 'C-413', '%s without a block comment above it' % match.group(1))
            continue
        name = re.match(r'^class (\w+)', line).group(1)
        end = next(row for row in range(number, len(source.lines) + 2) if row > len(source.lines)
                   or source.get_code_line(row).startswith('};'))
        first = next((row for row in range(number, end)
                      if re.match(r'^    (explicit )?%s\(' % name, source.get_code_line(row))), None)
        fixture = '/tests/' in source.relative_path and name.startswith(('Test', 'GenericTest'))
        if first is None:
            if above != '*/':
                add(number, 'C-413', 'class without a constructor and without a block comment above it')
            elif fixture:
                check_fixture_comment(source, number - 1, add)
            continue
        if above.startswith(('//', '*/')):
            add(number, 'C-413', 'comment above a class, it stands above the first constructor')
        if source.get_line(first - 1).strip() != '*/':
            add(first, 'C-413', 'first constructor without a block comment')
        elif fixture:
            check_fixture_comment(source, first - 1, add)
        else:
            start = next(row for row in range(first - 1, 0, -1) if source.get_line(row).strip() == '/*')
            if MAKING.match(source.get_line(start + 1)):
                add(start + 1, 'C-413', 'the comment of a class says what an object is, not that it is made')


def check_fixture_comment(source, end, add):
    """Check that the block comment that ends in a line begins with the words of a fixture."""
    start = next(row for row in range(end, 0, -1) if source.get_line(row).strip() == '/*')
    if not source.get_line(start + 1).rstrip().endswith(' test fixture.'):
        add(start + 1, 'C-413', 'the comment of a fixture is "Water tank test fixture."')


def check_block_starts(source, first_line, end, is_getter, add):
    """Check the blocks of one function, end is the line of its closing brace."""
    lines = source.code_lines[first_line - 1:end - 1]
    if is_getter and source.get_code_line(first_line).lstrip().startswith('return '):
        add(first_line, 'C-506', 'getter without its comment, // expose the level')
    if len([line for line in lines if line.rstrip().endswith((';', '{', '}'))]) < 2:
        return

    # a function that is one switch says with its name what the switch chooses
    if len([line for line in lines if re.match(r'^    [^\s}]', line) and not re.match(r'^    (case\b|default:)', line)]) == 1 and (
            lines[0].startswith('    switch (')):
        return
    for number in range(first_line, end):
        line = source.get_code_line(number)
        if source.get_line(number).strip() == '' or line.strip() == '' or re.match(r'^\s*(\}|case\b|default:|#)', line):
            continue
        if number != first_line and source.get_line(number - 1).strip() != '':
            continue
        if not re.match(r'^    return\b', line):
            add(number, 'C-506', 'block without a comment')


def check_names(source, add):
    """Check that no variable and no function has _ between its words."""
    for number, line in enumerate(source.code_lines, 1):
        if re.match(r'^\s*(#|namespace\b|using\b|\} // namespace)', line):
            continue
        for match in SNAKE_NAME.finditer(re.sub(r'\[\[\w+\]\]', '', line)):
            add(number, 'C-808', '%s is not in camelCase' % match.group(0))


def check_declarations(source, add):
    """Check [[nodiscard]] at the functions of a header that only answer."""
    is_in_class = False
    for number, line in enumerate(source.code_lines, 1):
        if re.match(r'^(class|struct)\b', line) or line.startswith('}'):
            is_in_class = not line.startswith('}')
        if (not source.relative_path.endswith('.h') or not RESULT_FUNCTION.match(line)
                or re.search(r'^\s*(virtual |static )*void \w|\b(from|to)[A-Z]\w*Type\(', line)
                or source.get_code_line(number - 1).rstrip().endswith('[[nodiscard]]')):
            continue

        # a member that is not const does something, and so does a free function with such a name
        rest = '\n'.join(source.code_lines[number - 1:])
        name = re.search(r'(\w+)\(', line).group(1)
        is_constant = re.match(r'[^;{]*\)\s*const\b', rest) is not None
        if is_constant or not ACTION.match(name) and (not is_in_class or name.startswith('get')):
            add(number, 'C-303', 'function that only answers without [[nodiscard]]')


def check_enums(source, add):
    """Check the values of every enum.

    A value enum has UNKNOWN = 0 and numbers, an enum of keys has bare names, flags are 1 << n, and an enum that is never stored
    or sent may have no number at all."""
    for number, line in enumerate(source.code_lines, 1):
        match = re.match(r'^\s*enum class (\w+)[^;]*\{\s*$', line)
        if match is None:
            continue
        end = next((row for row in range(number + 1, len(source.lines) + 1)
                    if source.get_code_line(row).lstrip().startswith('}')), number)
        rows = [row for row in range(number + 1, end) if re.match(r'^\s*[A-Z]\w*', source.get_code_line(row))]
        values = [source.get_code_line(row).strip() for row in rows]
        numbered = [value for value in values if '=' in value]
        is_key, is_flags = match.group(1).endswith('Key'), bool(values) and all(re.search(r'= 1 << \d+', value) for value in values)
        if is_key and numbered:
            add(number, 'C-903', 'an enum of keys lists bare names')
        elif numbered and not is_key:
            if not match.group(1).endswith('Type'):
                add(number, 'C-903', 'the name of an enum ends in Type')
            if not is_flags and not re.match(r'(UNKNOWN|DISABLED) = 0\b', values[0]):
                add(number, 'C-903', 'the first value is not UNKNOWN = 0')
        for row, value in zip(rows, values):
            if numbered and not is_key and '=' not in value or not value.endswith(','):
                add(row, 'C-903', 'value of an enum without its number or without the comma at the end')
            elif '//' not in source.get_line(row):
                add(row, 'C-903', 'value of an enum without a comment')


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
        if re.search(r'\bcheck (if|whether)\b', text):
            add(comment.first_line, 'C-513', 'check if, a check says what must be true: // name must not be empty')
        if DEAD_CODE.match(text):
            add(comment.first_line, 'C-505', 'code that is switched off, it is removed')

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
            if kind == 'class' and OPEN_INITIALIZER.match(line) and re.search(r'[{(=]$', line.rstrip()):
                add(number, 'C-401', 'member gets its first value in the class')
            if kind == 'struct' and EMPTY_FIELD.match(line):
                add(number, 'C-410', 'number, bool or enum of a struct without a first value')
            if MEMBER.match(line) and '//' not in source.get_line(number):
                add(number, 'C-402', 'member without a comment')
            elif MEMBER.match(line) and FRAGMENT.match(source.get_line(number).rpartition('//')[2].strip()):
                add(number, 'C-402', 'the comment of a member says what it is, also without its name: // name of the owner')
        depth += line.count('{') - line.count('}')


def check_test_bodies(source, add):
    """Check that every test uses the fixture of its file, and without this->."""
    if not is_in_scope(source.relative_path, 'tests'):
        return
    for match in re.finditer(r'(?m)^TEST_CASE(_METHOD)?\([^"]*"([^"]*)"', source.text):
        if ' ' not in match.group(2):
            add(source.text.count('\n', 0, match.start()) + 1, 'T-103', 'test name of one word, it is a sentence')
    if any(re.match(r'^class Test', line) for line in source.code_lines):
        for number, line in enumerate(source.code_lines, 1):
            if re.match(r'^(TEST_CASE|SCENARIO)\(', line):
                add(number, 'T-102', 'test without the fixture of its file')
    inside = False
    for number, line in enumerate(source.code_lines, 1):
        if line.startswith('TEST_CASE_METHOD('):
            inside = True
        elif line.startswith('}'):
            inside = False
        elif inside and 'this->' in line:
            add(number, 'T-107', 'this-> in the body of a test')


def check_idioms(source, add):
    """Check the idioms of the table.

    The scopes are all, headers, sources, tests and programs (sources outside tests). The views are code, with comments and texts
    blanked, and line, the line as it is."""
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
    check_file(root, source, add)
    check_includes(root, source, add)
    check_include_groups(source, add)
    check_declarations(source, add)
    check_enums(source, add)
    check_signatures(source, add)
    check_lookups(source, add)
    check_answer_comments(source, add)
    check_unused_includes(root, source, add)
    check_start_values(source, add)
    check_blocks(source, add)
    check_branches(source, add)
    check_requirements(source, add)
    check_trailing_comments(source, add)
    check_constant_comments(source, add)
    check_fixed_values(source, add)
    check_type_comments(source, add)
    check_names(source, add)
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
        pattern = LECTURE_NAME if folder == LECTURE_FOLDER else r'^[a-z][a-z0-9_]*$'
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
                    'NNN_subject in lower case' if folder == LECTURE_FOLDER else 'in lower case')))
            if not os.path.isfile(os.path.join(base, name, 'CMakeLists.txt')):
                findings.append((path, 0, 'C-201', 'project without CMakeLists.txt'))
            findings += check_readme(root, path)

            # a file with another ending is not checked, so it is not allowed
            for parent, _, names in os.walk(os.path.join(base, name)):
                for file in sorted(names):
                    relative = os.path.relpath(os.path.join(parent, file), root).replace(os.sep, '/')
                    if file.endswith(FOREIGN_ENDINGS) and relative not in checked:
                        findings.append((relative, 1, 'C-203', 'a C++ file ends in .h or .cpp'))

            # headers and sources are mirrors, only the code of one system has folders of its own
            files = {top: [os.path.relpath(os.path.join(parent, file), os.path.join(base, name, top)).replace(os.sep, '/')
                           for parent, _, names in os.walk(os.path.join(base, name, top)) for file in sorted(names)]
                     for top in ('include', 'src')}
            sources = [re.sub(r'^(posix|windows)/', '', file) for file in files['src']]
            for header in files['include']:
                if header.endswith('.h') and header[:-2] + '.cpp' not in sources and os.path.basename(header) != 'Settings.h':
                    findings.append(('%s/include/%s' % (path, header), 1, 'C-202', 'header without its source file'))
            for top, file in [(top, file) for top in files for file in files[top]]:
                if os.path.dirname(file) != os.path.dirname(file).lower():
                    findings.append(('%s/%s/%s' % (path, top, file), 1, 'C-203', 'folder name is not in lower case'))
                if top == 'src' and file.endswith('.h'):
                    findings.append(('%s/%s/%s' % (path, top, file), 1, 'C-202', 'header below src/'))
                elif top == 'src' and '/' in sources[files['src'].index(file)] and file[:-4] + '.h' not in files['include']:
                    findings.append(('%s/%s/%s' % (path, top, file), 1, 'C-202', 'source in a folder that include/ does not have'))
    return findings


def check_readme(root, path):
    """Check the README.md of a project: a title, one paragraph that says what the program shows, and three parts below it."""
    readme = os.path.join(root, path, 'README.md')
    if not os.path.isfile(readme):
        return [(path, 0, 'C-216', 'project without README.md')]
    with open(readme, encoding='utf-8') as file:
        lines = file.read().split('\n')
    findings = [(path, 0, 'C-216', 'README.md without the heading %s' % heading[3:]) for heading in README_HEADINGS
                if heading not in lines]
    if [line for line in lines if line.startswith('## ') and line not in README_HEADINGS]:
        findings.append((path, 0, 'C-216', 'README.md with another heading than Build, Run and Output'))
    above = '\n'.join(lines).partition('\n## ')[0].strip()
    if above.count('\n\n') > 1:
        findings.append((path, 0, 'C-216', 'README.md with more than one paragraph above its first heading'))

    # the empty lines count nowhere
    count = len([line for line in lines if line.strip()])
    output = len([line for line in lines[lines.index('## Output'):] if line.startswith('    ')]) if '## Output' in lines else 0
    limit = LONG_README_LINES if output >= LONG_OUTPUT else README_LINES
    if count > limit:
        findings.append((path, 0, 'C-216', 'README.md with %d lines of text, at most %d' % (count, limit)))

    # one form for the line about PowerShell, and each of several programs stands above its own output
    text = ' '.join(line.strip() for line in lines)
    if 'PowerShell' in text and 'In PowerShell type `cd build` and `ctest --output-on-failure` on two lines.' not in text.replace('  ', ' '):
        findings.append((path, 0, 'C-216', 'README.md with another sentence about PowerShell than the other projects'))
    if '## Run' in lines and '## Output' in lines:
        first, second = lines.index('## Run'), lines.index('## Output')
        programs = [line[4:] for line in lines[first:second] if re.match(r'^    (?!cd |gdb )', line)]
        shown = [line[6:] for line in lines[second:] if line.startswith('    $ ')]
        if not programs:
            findings.append((path, 0, 'C-216', 'README.md that runs no program, the test program is one'))
        elif len(programs) > 1 and shown != programs:
            findings.append((path, 0, 'C-216', 'README.md with several programs, each stands with its $ above its output'))
    if not lines[0].startswith('# ') or not re.match(r'^\w', ''.join(lines[1:2] + lines[2:3])):
        findings.append((path, 0, 'C-216', 'README.md does not start with a title and a sentence below it'))
    return findings
