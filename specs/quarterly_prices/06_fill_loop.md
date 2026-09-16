# Subtask 6: Update Fill() Loop for Quarter-Hourly Buffer

## File
`src/Tibber.hpp`

## What to do
Replace the Fill() loop (lines 129-152) with a conditional version that writes to `quarterlyPrice` with `MAX_QUARTER_HOURLY` when the flag is defined.

**Before (lines 129-152):**
```cpp
       JsonArray prices = priceInfo["today"];
       int outputIdx = -1;
       int inputIdx = 0;
       while (outputIdx < MAX_HOURLY) {
          String priceStartsAt = prices[inputIdx]["startsAt"].as<char *>();
          if ((priceStartsAt == currentStartsAt) || outputIdx > 0)
          {
             outputIdx = max(outputIdx, 0);
             if (inputIdx > prices.size() - 1)      // meed to start checking tomorrow
             {
                inputIdx = 0;
                prices = priceInfo["tomorrow"];
             }
             hourlyPrice[outputIdx] = prices[inputIdx]["total"].as<float>() * 100.0f;
             if (hourlyPrice[outputIdx] < hourlyPriceMin) {
                hourlyPriceMin = hourlyPrice[outputIdx] - 4;
             }
             if (hourlyPrice[outputIdx] > hourlyPriceMax) {
                hourlyPriceMax = hourlyPrice[outputIdx] + 4;
             }
             outputIdx++;
          }
          inputIdx++;
       }
```

**After:**
```cpp
       JsonArray prices = priceInfo["today"];
       int outputIdx = -1;
       int inputIdx = 0;
#ifdef TIBBER_QUARTER_HOURLY
       while (outputIdx < MAX_QUARTER_HOURLY) {
          String priceStartsAt = prices[inputIdx]["startsAt"].as<char *>();
          if ((priceStartsAt == currentStartsAt) || outputIdx > 0)
          {
             outputIdx = max(outputIdx, 0);
             if (inputIdx > prices.size() - 1)
             {
                inputIdx = 0;
                prices = priceInfo["tomorrow"];
             }
             quarterlyPrice[outputIdx] = prices[inputIdx]["total"].as<float>() * 100.0f;
             if (quarterlyPrice[outputIdx] < quarterlyPriceMin) {
                quarterlyPriceMin = quarterlyPrice[outputIdx] - 4;
             }
             if (quarterlyPrice[outputIdx] > quarterlyPriceMax) {
                quarterlyPriceMax = quarterlyPrice[outputIdx] + 4;
             }
             outputIdx++;
          }
          inputIdx++;
       }
#else
       while (outputIdx < MAX_HOURLY) {
          String priceStartsAt = prices[inputIdx]["startsAt"].as<char *>();
          if ((priceStartsAt == currentStartsAt) || outputIdx > 0)
          {
             outputIdx = max(outputIdx, 0);
             if (inputIdx > prices.size() - 1)      // meed to start checking tomorrow
             {
                inputIdx = 0;
                prices = priceInfo["tomorrow"];
             }
             hourlyPrice[outputIdx] = prices[inputIdx]["total"].as<float>() * 100.0f;
             if (hourlyPrice[outputIdx] < hourlyPriceMin) {
                hourlyPriceMin = hourlyPrice[outputIdx] - 4;
             }
             if (hourlyPrice[outputIdx] > hourlyPriceMax) {
                hourlyPriceMax = hourlyPrice[outputIdx] + 4;
             }
             outputIdx++;
          }
          inputIdx++;
       }
#endif
```

## Notes
- The loop logic is identical — only the buffer name and size constant change.
- `currentPrice` assignment (line 126) is shared between both modes and does not need conditional wrapping.
- The min/max adjustment (`- 4` / `+ 4`) is the same for both modes — it's just a visual padding for the chart Y-axis.
