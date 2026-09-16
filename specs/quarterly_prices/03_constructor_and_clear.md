# Subtask 3: Update Constructor and Clear() for Quarter-Hourly

## File
`src/Tibber.hpp`

## What to do

### 3a: Update constructor (lines 174-179)
Add initialization of `quarterlyPriceMin` and `quarterlyPriceMax` with the same defaults as the hourly pair.

**Before:**
```cpp
   Tibber() :
      currentPrice(0.0f),
      hourlyPriceMin(200.0f),
      hourlyPriceMax(-200.0f)
   {
      Clear();
   }
```

**After:**
```cpp
   Tibber() :
      currentPrice(0.0f),
      hourlyPriceMin(200.0f),
      hourlyPriceMax(-200.0f),
      quarterlyPriceMin(200.0f),
      quarterlyPriceMax(-200.0f)
   {
      Clear();
   }
```

### 3b: Update Clear() (lines 183-186)
Add a `memset` for the quarter-hourly buffer.

**Before:**
```cpp
   void Clear()
   {
      memset(hourlyPrice,  0, sizeof(hourlyPrice));
   }
```

**After:**
```cpp
   void Clear()
   {
      memset(hourlyPrice,        0, sizeof(hourlyPrice));
      memset(quarterlyPrice,   0, sizeof(quarterlyPrice));
   }
```

## Notes
- `Clear()` zeroes both buffers unconditionally — this is fine since only one is used at a time.
- The constructor initializes all four min/max pairs to the same defaults.
