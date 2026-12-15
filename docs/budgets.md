# Size budgets

The lite profile's size probe must fit the budgets below. The ARM CI job fails when any section of the probe exceeds its budget.

## Current budgets

| Section | Measured (bytes) | Budget (bytes)
| --- | --- | --- |
| text | 15500 | 19375
| data | 96 | 120 
| bss | 516 | 645

Measured on **2026-12-05** at commit <short hash>, with arm-none-eabi-gcc   10.3.Rel2 and the arm-binary-probe-ci preset. The STM32F446RE has 512 KB of flash and 128 KB of RAM.

## How it is measured

The probe in probe/ links the lite profile for the Cortex-M4F and renders engine blocks in a loop, so the image holds the DSP path and nothing else. The job reads the three sizes with:

```sh
arm-none-eabi-size probe/size_probe
```

Not counted: the stack and the heap. Both are RAM regions reserved by the linker script, which arrives in P9.

## Changing a budget

A budget changes only in a commit whose message says why. Add a history row in the same commit.

## History

| Date | Commit | text | data | bss | Reason |
| --- | --- | --- | --- | --- | --- |
| <YYYY-MM-DD> | <short hash> | <budget> | <budget> | <budget> | First measurement plus 25% |

## What will hit the RAM budget first

<Teach-back: your paragraph, written from memory.>