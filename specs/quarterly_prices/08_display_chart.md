# Subtask 8: Update Display Chart Call for Quarter-Hourly

## File
`src/Display.hpp`

## What to do
Replace the single `DrawStepGraph` call (line 620) with a conditional that uses the quarter-hourly buffer and 48 items when the flag is defined. Additionally, update `DrawStepGraph` to support hiding value labels and showing whole-hour x-axis labels for quarter-hourly data.

### 8a: Update `DrawStepGraph` declaration (line 56)

Add a `bool showValues = true` parameter:

```cpp
   void DrawStepGraph(int x, int y, int dx, int dy, String title, int xMin, int xMax, int yMin, int yMax, float values[], float values2[], float nightZone1 = 0, float nightZone2 = 0, int yTextSize = 1, bool showValues = true);
```

### 8b: Update `DrawStepGraph` implementation (line 414)

Add `bool showValues` parameter to the definition. Conditionally skip value label rendering:

```cpp
 void WeatherDisplay::DrawStepGraph(int x, int y, int dx, int dy, String title, int xMin, int xMax, int yMin, int yMax, float values[], float values2[], float nightZone1, float nightZone2, int yTextSize, bool showValues)
```

Wrap the value label drawing in `showValues &&`:

```cpp
       if (showValues && i >= xMin && i < xMax) {
          canvas.drawCentreString(String(rounded), xStep/2 + graphX + i * xStep, yPos + 5, 1);
       }
```

Update the x-axis label loop to show whole hours when `xMax > 12`:

```cpp
    canvas.setTextSize(1);
    for (int i = 1; i <= xMax; i++) {
       if (xMax <= 12) {
          canvas.drawCentreString(String(i), graphX + i * xStep, graphY + graphDY + 5, 1);
       } else if (i % 4 == 0) {
          canvas.drawCentreString(String(i / 4), graphX + i * xStep, graphY + graphDY + 5, 1);
       }
    }
```

### 8c: Update the call site (line 620)

```cpp
#ifdef TIBBER_QUARTER_HOURLY
     DrawStepGraph(245, 35, 685, 240, "Tibber price 12h (Eur/kWh)", 0, 48, myData.tibber.quarterlyPriceMin, myData.tibber.quarterlyPriceMax, myData.tibber.quarterlyPrice, NULL, 0, 0, 2, false);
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
- `showValues = false` hides the inline price labels above each step — only the plot line/bars are drawn.
- When `xMax > 12`, x-axis labels show whole hours: every 4th tick (positions 4, 8, 12, ... 48) displays 1, 2, 3, ... 12.
- `Data.hpp` and `main.cpp` do not need changes — `myData.tibber` is the same object, just with different active buffers.
