# Subtask 10: Align Graph Data Placement with the X-Axis Ticks

## File
`src/Display.hpp`

## Problem
The graph functions placed tick labels with a **float** step but placed the
data points with an **integer** division:

```cpp
float  xStep  = graphDX / xMax;              // float, used for tick labels
int    xPos   = graphX + graphDX / xMax * i; // integer, used for data points
```

With `xMax = 48` (quarter-hourly mode) and `graphDX = 653`, the integer step
truncates to `13` px instead of `13.6`, so every plotted point drifts
progressively left of its tick. By the last slot the data ended ~29px short
of the right edge: the step graph "stopped" at the 12h point while the axis
(and its "12" tick) extended slightly beyond the drawn data.

The same truncation affects the hourly mode (`653 / 12 = 54` instead of
`54.4`, ~5px drift — barely visible) and both bottom-row charts.

## What to do
Use the already-declared float `xStep` for data placement in all three graph
functions, so the plotted data spans exactly the same range as the axis.

### 10a: `DrawGraph` (lines 378, 395)
Replace, in both the `values` and `values2` loops:

```cpp
int   xPos     = graphX + graphDX / xMax * i;
```

with:

```cpp
int   xPos     = graphX + i * xStep;
```

### 10b: `DrawStepGraph` (lines 469, 492)
Same replacement in both the `values` and `values2` loops.

### 10c: `DrawDualGraph` (lines 556, 579)
The bars loop used the same truncating expression with `(xMax - xMin)`:

```cpp
int   xPos     = graphX + graphDX / (xMax - xMin) * i;
```

Replace with the float step, matching the tick-label loop:

```cpp
int   xPos     = graphX + i * xStep;
```

(`xMin` is 0 at every call site, so `xStep = graphDX / xMax` is the correct
per-slot width; the bar-width computation `graphDX / (xMax - xMin) - 4`
stays integer and unchanged.)

## Notes
- Each function already declared `float xStep = graphDX / xMax;` for the tick
  labels — the fix only switches the data loops to use it, no new variables.
- After the fix the last data point lands exactly on the right edge of the
  graph frame, under the last tick label, so the axis ends at exactly the
  12h (or 7d) mark and the graph rendering follows it.
- All three chart functions are fixed for consistency, even though the
  quarterly Tibber chart was the only one with a visible drift.
