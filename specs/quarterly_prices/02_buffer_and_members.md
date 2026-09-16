# Subtask 2: Add Buffer Size Macro and New Data Members to Tibber Class

## File
`src/Tibber.hpp`

## What to do

### 2a: Add buffer size macro
After the existing `#define MAX_HOURLY   13` (line 53), add:

```cpp
#define MAX_QUARTER_HOURLY 100
```

### 2b: Add new data members
After the existing `float  hourlyPrice[MAX_HOURLY];` (line 64), add:

```cpp
    float  quarterlyPrice[MAX_QUARTER_HOURLY];        //!< prices per 15min
    float  quarterlyPriceMin;
    float  quarterlyPriceMax;
```

## Context (Tibber.hpp before, lines 53-65)
```cpp
#define MAX_HOURLY   13

/**
  * Class for reading all the Tibber price data
  */
class Tibber
{
public:
   float  hourlyPriceMin;
   float  hourlyPriceMax;
   float  currentPrice;
   float  hourlyPrice[MAX_HOURLY];        //!< prices per hour
```

## Context (Tibber.hpp after)
```cpp
#define MAX_HOURLY   13
#define MAX_QUARTER_HOURLY 100

/**
  * Class for reading all the Tibber price data
  */
class Tibber
{
public:
   float  hourlyPriceMin;
   float  hourlyPriceMax;
   float  currentPrice;
   float  hourlyPrice[MAX_HOURLY];        //!< prices per hour
   float  quarterlyPrice[MAX_QUARTER_HOURLY];        //!< prices per 15min
   float  quarterlyPriceMin;
   float  quarterlyPriceMax;
```

## Notes
- Both buffers coexist. Only one is populated at compile time.
- The inactive buffer stays zeroed by `memset` in `Clear()`.
- `currentPrice` is shared — it exists in both modes (current 15min price vs current hourly price).
- `quarterlyPriceMin` and `quarterlyPriceMax` are initialized to the same defaults as the hourly pair in the constructor.
