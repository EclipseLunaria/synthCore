import subprocess
import os
from pprint import pprint
PROBE_PATH = "build/ci/arm-binary-probe/tests/arm/budget_test"
BUDGETS_PATH = "docs/budgets.md"
BUDGET_KEYS = ["text", "data", "bss"]

print("Absolute PATHS:")
print(f"Probe Path: {os.path.abspath(PROBE_PATH)}")
print(f"Budgets Path: {os.path.abspath(BUDGETS_PATH)}")
print()
def parse_budgets():
    fprobe = open(BUDGETS_PATH)
    result = {}

    def get_budget_value(line: str) -> int: 
        return int(line.split('|')[-1])

    for line in fprobe.readlines():
        for key in BUDGET_KEYS:
            if f'| {key} |' in line:
                result[key] = get_budget_value(line)
        if all(key in result.keys() for key in BUDGET_KEYS):
            break

    for key in BUDGET_KEYS:
        if key not in result.keys():
            print(f'Budget Parse Error: {key} not found in results.')
            pprint(result, indent=4)
            exit(1)
            
    return result

def parse_probe():
    result = subprocess.run(["arm-none-eabi-size", f"{PROBE_PATH}"], capture_output=True, text=True).stdout.split('\n')[1].split('\t')
    
    return {
        "text": int(result[0]),
        "data": int(result[1]),
        "bss":  int(result[2])
    }

def main():

    # ensure both paths exist

    if not os.path.exists(BUDGETS_PATH):
        print(f"Error: {BUDGETS_PATH} does not exist")
        exit(1)

    if not os.path.exists(PROBE_PATH):
        print(f"Error: {PROBE_PATH} does not exist")
        exit(1)

    # parse the values that will be compared
    budget_values = parse_budgets()
    print("Budget Values:")
    pprint(budget_values, indent=4)

    probe_values = parse_probe()
    print("Probe Values:")
    pprint(probe_values, indent=4)
    print()

    for key, val in probe_values.items():
        if(val > budget_values[key]):
            print(f"Error: Probe value for {key} exceeds budget, was {val} and expected to be below {budget_values[key]}")
            exit(1)
    print("SUCCESS: all binary probe segment values are withing budget.")

if __name__ == "__main__":
    main()
    exit(0)
