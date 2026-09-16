# Subtask 8: Update Display Chart Call for Quarter-Hourly

## File
`src/Display.hpp`

## What to do
Replace the single `DrawStepGraph` call (line 620) with a conditional that uses the quarter-hourly buffer and 48 items when the flag is defined.

**Before (line 620):**
```cpp
    DrawStepGraph(245, 35, 685, 240, "Tibber price 12h (Eur/kWh)", 0, 12, myData.tibber.hourlyPriceMin, myData.tibber.hourlyPriceMax, myData.tibber.hourlyPrice, NULL, 0, 0, 2);
```

**After:**
```cpp
#ifdef TIBBER_QUARTER_HOURLY
    DrawStepGraph(245, 35, 685, 240, "Tibber price 12h (Eur/kWh)", 0, 48, myData.tibber.quarterlyPriceMin, myData.tibber.quarterlyPriceMax, myData.tibber.quarterlyPrice, NULL, 0, 0, 2);
#else
    DrawStepGraph(245, 35, 685, 240, "Tibber price 12h (Eur/kWh)", 0, 12, myData.tibber.hourlyPriceMin, myData.tibber.hourlyPriceMax, myData.tibber.hourlyPrice, NULL, 0, 0, 2);
#endif
```

## Notes
- 48 items = 12 hours of quarter-hourly data (4 items per hour × 12 hours).
- `xMax` changes from 12 → 48 (chart width is 685px, so each bar is ~14px wide).
- The chart label stays "12h" since 48 quarter-hours = 12 hours.
- The `NULL` secondary data array remains unused.
- Night zone arguments (0, 0) remain unchanged — they are computed from weather data and apply equally to both modes.
- `Data.hpp` and `main.cpp` do not need changes — `myData.tibber` is the same object, just with different active buffers.
