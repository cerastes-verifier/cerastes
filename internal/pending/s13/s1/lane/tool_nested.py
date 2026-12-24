"""viper_mutate's own main(), with `check_rows` narrowed to the rows inside item 17's nested blocks (the tool cannot select them itself)."""
import sys
sys.path.insert(0,str(__import__('pathlib').Path(__file__).resolve().parent))
from nested import *
orig=vm.check_rows
def narrowed(lines,rows,expected_lines,test_file):
    nb=blocks(lines)
    return [n for n in orig(lines,rows,expected_lines,test_file) if n in nb]
vm.check_rows=narrowed
vm.rt.install_stop_handlers()
sys.exit(vm.main(sys.argv[1:]))
