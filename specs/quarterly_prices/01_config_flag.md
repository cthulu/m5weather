# Subtask 1: Add TIBBER_QUARTER_HOURLY Config Flag

## File
`src/Config.hpp`

## What to do
Add a single line near the top of the file (after the license header, before `#define VERSION`):

```cpp
#define TIBBER_QUARTER_HOURLY   // comment out for hourly (default)
```

## Context (Config.hpp before)
```cpp
#pragma once

#define VERSION          "Version 1.1"
#define CITY_NAME        "City"
```

## Context (Config.hpp after)
```cpp
#pragma once

#define TIBBER_QUARTER_HOURLY   // comment out for hourly (default)
#define VERSION          "Version 1.1"
#define CITY_NAME        "City"
```

## Notes
- This macro controls compile-time behavior for the entire feature.
- When **defined** (current state): quarter-hourly mode is enabled.
- When **commented out / absent**: falls back to existing hourly behavior.
- This file is the single source of truth — users toggle it to switch modes.
