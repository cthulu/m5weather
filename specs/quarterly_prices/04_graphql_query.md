# Subtask 4: Update GraphQL Query for Quarter-Hourly Resolution

## File
`src/Tibber.hpp`

## What to do
Replace the hardcoded GraphQL query string (lines 96-100) with a conditional that uses `priceInfo(resolution: QUARTER_HOURLY)` when the flag is defined.

**Before (lines 96-100):**
```cpp
      String payload = R"string_literal(
{
    "query": "{\n  viewer {\n    homes {\n      currentSubscription {\n        priceInfo {\n          current {\n            total\n            startsAt\n          }\n          today {\n            total\n            startsAt\n          }\n          tomorrow {\n            total\n            startsAt\n          }\n        }\n      }\n    }\n  }\n}"
}
      )string_literal";
```

**After:**
```cpp
#ifdef TIBBER_QUARTER_HOURLY
      String payload = R"string_literal(
{
    "query": "{\n  viewer {\n    homes {\n      currentSubscription {\n        priceInfo(resolution: QUARTER_HOURLY) {\n          current {\n            total\n            startsAt\n          }\n          today {\n            total\n            startsAt\n          }\n          tomorrow {\n            total\n            startsAt\n          }\n        }\n      }\n    }\n  }\n}"
}
      )string_literal";
#else
      String payload = R"string_literal(
{
    "query": "{\n  viewer {\n    homes {\n      currentSubscription {\n        priceInfo {\n          current {\n            total\n            startsAt\n          }\n          today {\n            total\n            startsAt\n          }\n          tomorrow {\n            total\n            startsAt\n          }\n        }\n      }\n    }\n  }\n}"
}
      )string_literal";
#endif
```

## Notes
- The only API-level change is `priceInfo` → `priceInfo(resolution: QUARTER_HOURLY)`.
- The response structure is identical: `current`, `today`, `tomorrow` arrays with `total` and `startsAt` fields.
- The quarter-hourly response has 96 items per day instead of 12.
- Keep the `#else` branch for backward compatibility when `TIBBER_QUARTER_HOURLY` is not defined.
