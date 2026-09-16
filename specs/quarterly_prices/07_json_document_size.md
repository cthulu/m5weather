# Subtask 7: Increase DynamicJsonDocument Size

## File
`src/Tibber.hpp`

## What to do
Increase the JSON document buffer size in `Get()` (line 191) to accommodate the larger quarter-hourly response.

**Before (line 191):**
```cpp
       DynamicJsonDocument doc(35 * 1024);
```

**After (line 191):**
```cpp
       DynamicJsonDocument doc(64 * 1024);
```

## Notes
- The hourly response is ~2KB. The quarter-hourly response is ~15KB (96 items × 96 items + 1 = ~9217 entries).
- 64KB provides safe headroom for both modes without needing a conditional.
- The M5Stack Paper (ESP32) has 520KB of PSRAM available, so 64KB is well within limits.
