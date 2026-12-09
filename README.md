# Irrigation Water Budget Controller

A C++ console application for Agriculture Management that simulates a 7-day priority-based irrigation schedule across multiple farm plots while enforcing a protected minimum reservoir level.

## Features

- **Priority-Based 7-Day Scheduling:** Sorts farm plots by priority (`1` = highest) and runs a 7-day irrigation cycle so critical crops receive water first.
- **Protected Reserve Enforcement:** Safeguards the minimum water threshold (`protectedLevel`) using custom exception handling (`WaterBudgetException`), denying requests that would breach the reserve without crashing.
- **Real-Time Reservoir Trace & Summary:** Tracks a single shared water level across all plots, logs remaining and usable water after every request, and outputs a 7-day summary of total approvals and denials.

## OOP Concepts Used

### Primary Concepts
- **Static Data Members & Member Functions:** `Reservoir` uses `static` variables (`waterLevel`, `protectedLevel`) and `static` methods (`initialize()`, `allocateWater()`, `reportStatus()`) to manage a single shared water resource without instantiating the class.
- **Constant Data Members & Member Functions:** `Plot` uses `const` attributes (`plotId`, `dailyWaterReq`) initialized via a member initializer list, along with `const` getters and scheduler methods to prevent unintended state modification.

### Supporting Concepts
- **Classes & Objects:** Structured around `Plot`, `Reservoir`,
