import subprocess, argparse, os
from pprint import pprint

# Parse Args
arg_parser = argparse.ArgumentParser()
arg_parser.add_argument("-b", "--binary", type=str, help="Binary path to the executable being probed")
arg_parser.add_argument("--arm", "-a", action="store_true", help="searches for arm-none-eabi executable.")
args = arg_parser.parse_args()

FORBIDDEN_SYMBOLS = {
    "Heap": {
        "reason": "Dynamic Memory Allocation is forbidden.",
        "symbols": [
            "malloc",
            "free",
            "realloc",
            "reentrant_r",
            "std::get_new_handler",
            "operator new",
            "operator new(unsigned int)",
            "operator new[](unsigned int)",
            "operator delete",
            "operator delete(void*)",
            "operator delete[](void*)",
            "_sbrk",
        ]
    },
    "Exception": {
        "reason": "Exception handling is forbidden.",
        "symbols": [
            "__cxa_get_globals",
            "__cxa_throw",
            "_gxx_personality_v0",
            "__aeabi_unwind_cpp_pr"
        ]
    },
    "RTTI": {
        "reason": "Run-time type information is forbidden.",
        "symbols": [
            "typeinfo for std::type_info"
        ]
    },
    "IO": {
        "reason": "Input/Output operations are forbidden.",
        "symbols": [
            "putc",
            "printf",
            "fopen",
            "fclose"
        ]
    }
}

BINARY_PATH = args.binary
NM_EXECUTABLE = "arm-none-eabi-nm" if args.arm else "nm"

print(f"BINARY_PATH: {BINARY_PATH}")
print(f"NM_EXECUTABLE: {NM_EXECUTABLE}")

def read_binary_symbols(only_symbols: bool = True):
    output = subprocess.run([NM_EXECUTABLE, BINARY_PATH, "--format=just-symbols" if only_symbols else "", "-C"], capture_output=True, text=True, )
    return set([x.strip() for x in output.stdout.split('\n')])

def main():

    found_symbols = read_binary_symbols()
    forbidden_symbol_count = 0
    forbidden_symbol_found = []
    
    print("\nChecking for forbidden symbols...")
    for category, info in FORBIDDEN_SYMBOLS.items():
        print(f"Checking {category} symbols...")
        for symbol in info["symbols"]:
            if symbol in found_symbols:
                print(f"\t\033[31m'{symbol + "'":<35}Found:\t {info['reason']}\033[0m")
                forbidden_symbol_count += 1
                forbidden_symbol_found.append(f"{category}: {symbol}")
            else:
                print(f"\t\033[32m'{symbol + "'":<35}OK\033[0m")

    if forbidden_symbol_count:
        print(f"Test Failure: Found {forbidden_symbol_count} forbidden symbols")
        for s in forbidden_symbol_found:
            print(s)
        pprint(read_binary_symbols(False), indent=4)
    else:
        print("Test Passed: No forbidden symbols found.")
    exit(forbidden_symbol_count)

if __name__ == "__main__":
    main()