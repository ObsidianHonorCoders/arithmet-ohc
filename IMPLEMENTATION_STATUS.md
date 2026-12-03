# Implementation Status

This document describes only the current repository state.
Historical notes are tracked in `CHANGELOG.md`.

## What's Working ✅

| Component | Status | Notes |
|-----------|--------|-------|
| Build System | ✅ | CMake presets and scripts configured |
| Cross-Platform Support | ✅ | Windows, Linux, macOS targets configured |
| CI/CD Pipeline | ✅ | Multi-platform workflow present |
| Bot Interface | ✅ | All three bots have same contract |
| Calileus Bot | ✅ | Arithmetic parser with precedence, parentheses, unary signs, and numeric literals |
| Luis and Marco Bots | ❌ | Still return hardcoded `0.0` |
| Test Framework | ✅ | Google Test configured; focused Calileus tests added |
| Project Structure | ✅ | Ready for development |

## What's TODO ⚠️

| Component | Status | Priority | Effort |
|-----------|--------|----------|--------|
| Luis and Marco Bot Implementations | ❌ | P1 | High |
| Shared Input and Error Contract | ❌ | P2 | Medium |
| Tests Across All Bots | ⚠️ | P1 | Medium |
| API Documentation | ❌ | P2 | Medium |

## Bot Implementation Details

### Current State

Calileus's bot evaluates `+`, `-`, `*`, and `/` with standard precedence,
parentheses, unary signs, and decimal or scientific-notation literals. It throws
`std::invalid_argument` for malformed or out-of-range input and
`std::domain_error` for division by zero. Luis and Marco's bots still return
hardcoded `0.0`.

**Files**:
- `src/aritmetic_bot_luis/bot_functions.cpp` (lines 16-23)
- `src/aritmetic_bot_marco/bot_functions.cpp` (lines 16-23)
- `src/aritmetic_bot_calileus/bot_functions.cpp`

### Remaining Implementation Work

The remaining bots should:
1. Parse mathematical expressions
2. Evaluate following standard operator precedence
3. Handle supported operators: `+`, `-`, `*`, `/`
4. Support parentheses for grouping
5. Return double precision result

The current Calileus bot tests cover these representative expressions:

```cpp
calculate("2 + 2")           →  4.0
calculate("10 - 3")          →  7.0
calculate("3 * 4")           → 12.0
calculate("10 / 2")          →  5.0
calculate("2 + 3 * 4")       → 14.0  // Precedence: * before +
calculate("(2 + 3) * 4")     → 20.0  // Parentheses override
calculate("10 - 3 + 2")      →  9.0  // Left associativity
```

## Test Coverage

`tests/test_calileus_bot.cpp` covers basic operations, precedence and
associativity, parentheses, unary signs, decimal/scientific notation, malformed
input, and division by zero. Luis and Marco still need equivalent implementation
and coverage.

## Next Steps

1. Agree on a shared expression and error contract
2. Implement Luis and Marco's evaluators
3. Add equivalent tests for all bot implementations
4. Document the public input and error specification

See the organization-level contributing policy (inherited from the org `.github` repository) for how to contribute.
