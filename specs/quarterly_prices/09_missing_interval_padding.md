# Subtask 9: Pad Missing Intervals with the Previous Price

## File
`src/Tibber.hpp`

## Problem
The `Fill()` loop reads price entries unconditionally:

```cpp
quarterlyPrice[outputIdx] = prices[inputIdx]["total"].as<float>() * 100.0f;
```

When the API returns fewer entries than the output window needs (a short or
missing `tomorrow` array, or an entry without a `total` field), an
out-of-range `JsonArray` index yields a null variant, and `.as<float>()` on
null silently produces `0.0`. Those zeros were written straight into the
output buffer, so the chart rendered a spike down to 0 and dragged
`quarterlyPriceMin` down to −4 via the min/max adjustment.

The old "switch to tomorrow" guard had the same weakness:

```cpp
if (inputIdx > prices.size() - 1)
```

`size()` returns an unsigned type, so an empty array underflows the
comparison and the guard never fires.

## What to do
Track the last valid price and reuse it to pad any interval the input arrays
don't cover, in both the quarter-hourly and hourly branches.

### 9a: Declare the padding state (shared, before the `#ifdef`)

```cpp
       JsonArray prices = priceInfo["today"];
       JsonArray tomorrow = priceInfo["tomorrow"];
       int outputIdx = 0;
       int inputIdx = 0;
       bool usingTomorrow = false;
       float lastPrice = currentPrice;   // pads missing intervals at the end of the input arrays

       // skip entries that start before the current interval
       while (inputIdx < (int)prices.size()) {
          String priceStartsAt = prices[inputIdx]["startsAt"].as<const char *>();
          if (priceStartsAt == currentStartsAt) {
             break;
          }
          inputIdx++;
       }
```

The alignment loop replaces the old `(priceStartsAt == currentStartsAt) ||
outputIdx > 0` condition, which re-read the input array on every output slot.

### 9b: Rewrite both fill loops

Replace the quarter-hourly branch with:

```cpp
#ifdef TIBBER_QUARTER_HOURLY
       while (outputIdx < MAX_QUARTER_HOURLY) {
          if (inputIdx >= (int)prices.size() && !usingTomorrow) {
             // today's entries are exhausted: continue with tomorrow's
             prices = tomorrow;
             inputIdx = 0;
             usingTomorrow = true;
          }
          if (inputIdx < (int)prices.size()) {
             JsonVariant total = prices[inputIdx]["total"];
             if (!total.isNull()) {
                lastPrice = total.as<float>() * 100.0f;
             }
             inputIdx++;
          }
          quarterlyPrice[outputIdx] = lastPrice;
          if (quarterlyPrice[outputIdx] < quarterlyPriceMin) {
             quarterlyPriceMin = quarterlyPrice[outputIdx] - 4;
          }
          if (quarterlyPrice[outputIdx] > quarterlyPriceMax) {
             quarterlyPriceMax = quarterlyPrice[outputIdx] + 4;
          }
          outputIdx++;
       }
#else
       while (outputIdx < MAX_TIBBER) {
          if (inputIdx >= (int)prices.size() && !usingTomorrow) {
             // today's entries are exhausted: continue with tomorrow's
             prices = tomorrow;
             inputIdx = 0;
             usingTomorrow = true;
          }
          if (inputIdx < (int)prices.size()) {
             JsonVariant total = prices[inputIdx]["total"];
             if (!total.isNull()) {
                lastPrice = total.as<float>() * 100.0f;
             }
             inputIdx++;
          }
          hourlyPrice[outputIdx] = lastPrice;
          if (hourlyPrice[outputIdx] < hourlyPriceMin) {
             hourlyPriceMin = hourlyPrice[outputIdx] - 4;
          }
          if (hourlyPrice[outputIdx] > hourlyPriceMax) {
             hourlyPriceMax = hourlyPrice[outputIdx] + 4;
          }
          outputIdx++;
       }
#endif
```

## Notes
- Missing intervals now flat-line at the last known price instead of crashing
  to 0, which also keeps the y-axis autoscale correct.
- `lastPrice` starts at the current price, so even a response with empty
  `today` and `tomorrow` arrays renders a flat line at the current price
  rather than zeros.
- The today→tomorrow switch is guarded by the `usingTomorrow` flag instead of
  the unsigned `prices.size() - 1` comparison; once both arrays are exhausted
  the loops stop consuming input and pad with `lastPrice`.
- The hourly branch had the same latent bug and is fixed identically, so both
  modes stay in sync.
- No changes to `Display.hpp`, `Data.hpp`, or `main.cpp` — the buffers and
  their sizes are unchanged, only the values written into them.
