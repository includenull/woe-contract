# WaxOnEdge Swap Contract

A smart contract deployed on the WAX blockchain that acts as a **DEX aggregator**, routing token swaps across multiple decentralized exchanges in a single transaction. Users send tokens with a specially formatted memo describing the swap route, and the contract executes each hop sequentially, returning the final token to the user.

## Supported DEX Platforms

| Code | Platform | Contract | Type |
|------|----------|----------|------|
| `a2` | Alcor v2 | `swap.alcor` | Concentrated liquidity AMM |
| `ad` | Alcor DEX | `alcordexmain` | Order book |
| `d` | Defibox | `swap.box` | AMM |
| `t` | Taco Swap | `swap.taco` | AMM |
| `a` | Adex | `swap.adex` | AMM |
| `n` | NeftyBlocks | `swap.nefty` | AMM |
| `wf` | WaxFusion | `dapp.fusion` | Liquid staking (WAX/LSWAX) |

## How It Works

### 1. Entry Point: Token Transfer

When a user transfers tokens to the contract, the `on_transfer` notification handler is triggered. Transfers originating from DEX contracts themselves are ignored to prevent re-entry loops.

### 2. Memo Format

The memo encodes the entire swap route:

```
swap,<min_return>,<SYMBOL>@<contract>|<PAIR_ID>@<src>-<PAIR_ID>@<src>-...
```

**Fields:**
- `swap` — action type (only `swap` is supported)
- `min_return` — minimum amount of the final token expected (slippage protection, in raw integer units)
- `SYMBOL` — symbol code of the expected output token (e.g. `WAX`)
- `contract` — token contract of the expected output (e.g. `eosio.token`)
- `PAIR_ID@src` — each hop in the route, separated by `-`. `PAIR_ID` is the pool identifier and `src` is the DEX code from the table above

**Example:**
```
swap,10000000,WAX@eosio.token|SHITAC@t-29@a-291@d
```
This swaps the sent token through TacoSwap pool `SHITAC`, then Adex pool `29`, then Defibox pool `291`, expecting at least `10000000` units of `WAX@eosio.token` back.

### 3. Swap Chain Execution

1. **`startSwapChain`** executes the first hop of the route, then schedules a `runstep` inline action.
2. **`runstep`** is called recursively for each remaining hop:
   - Detects refunds from the previous hop (e.g. partial fills on Alcor order book) and returns them to the user.
   - Calculates the received amount by comparing balances before and after the swap.
   - Sends tokens to the next DEX with the appropriate memo format.
   - Calls itself for the next hop.
3. **Final step** (no more hops remaining):
   - Validates the output token matches the expected symbol and contract.
   - Deducts a **0.30% protocol fee** (sent to `piggybank.we`).
   - Checks slippage: asserts the final amount >= `min_return`.
   - Transfers the result back to the user.

### 4. WaxFusion Liquid Staking

The `wf` source handles WAX/LSWAX conversions through the WaxFusion protocol (`dapp.fusion`):
- **WAX -> LSWAX**: stakes WAX to get sWAX, then liquifies sWAX into LSWAX.
- **LSWAX -> WAX**: unliquifies LSWAX to sWAX, then performs an instant redemption for WAX.

Conversion rates are calculated using the global state of the WaxFusion singleton with overflow-safe `mulDiv` arithmetic.

### 5. Fee Structure

- **0.30%** protocol fee on most swaps, sent to `piggybank.we`.
- **0% fee** for single-hop routes through Alcor DEX order book (`ad`).

### 6. Safety

- The `safecast.hpp` library provides overflow-safe arithmetic for `uint128_t` / `int64_t` conversions.
- Transfers from DEX contracts are discarded to prevent re-entrancy.

## Actions

| Action | Description |
|--------|-------------|
| `on_transfer` | Notification handler. Parses memo and initiates the swap chain. |
| `runstep` | Internal recursive action. Executes one hop and schedules the next. |
| `madeonwoe` | No-op action used as a transaction marker for tracking/branding. |

## Project Structure

```
.
├── build.sh                     # Build script
├── src/
│   ├── contractwork.cpp         # Main contract source
│   └── include/
│       └── safecast.hpp         # Overflow-safe math library
├── contractwork.wasm            # Compiled WebAssembly (build output)
└── contractwork.abi             # ABI definition (build output)
```

## Building

### Prerequisites

- [EOSIO CDT](https://github.com/AntelopeIO/cdt) (Contract Development Toolkit) installed and `eosio-cpp` available in PATH.

### Compile

```bash
chmod +x build.sh
./build.sh
```

Or manually:

```bash
eosio-cpp src/contractwork.cpp -o contractwork.wasm --abigen -I src/include/
```

This produces `contractwork.wasm` and `contractwork.abi` in the project root.

### Deploy

```bash
cleos set contract <account> . contractwork.wasm contractwork.abi -p <account>@active
```

The contract account needs `eosio.code` permission to send inline actions:

```bash
cleos set account permission <account> active \
  '{"threshold":1,"keys":[{"key":"<PUBLIC_KEY>","weight":1}],"accounts":[{"permission":{"actor":"<account>","permission":"eosio.code"},"weight":1}]}' \
  owner -p <account>@owner
```

## Possible Improvements

### Architecture

- **Separate header files**: Extract struct definitions (pair schemas, pool schemas, DEX table structs) into dedicated `.hpp` headers. The single-file approach makes the contract harder to maintain as more DEX integrations are added.
- **DEX adapter pattern**: Each DEX integration duplicates logic across `fetchPool` and `processSwap`. An abstract adapter interface per DEX would reduce branching and make adding new DEX platforms a matter of adding a single new class.

### Security

- **Fee wallet hardcoded**: `piggybank.we` is hardcoded. Moving this to a singleton config table would allow changing it without redeploying the contract.

### Functionality

- **Multi-hop fee optimization**: Currently the fee is either 0% (single-hop Alcor order book) or 0.30%. A tiered fee model based on route complexity or volume could be more competitive.
- **Configurable fee**: Store the fee rate in a singleton or config table so it can be adjusted via an admin action without redeploying.
- **More DEX integrations**: Support for additional WAX DEX platforms as they emerge.

### Code Quality

- **Unit tests**: No test suite exists. Adding Hydra or EOSIO testing framework tests for each swap path, edge cases (refunds, zero amounts, invalid memos), and fee calculations would improve reliability.
- **Consistent naming**: Mix of `snake_case` and `camelCase` across function names (`fetchPool` vs `get_balance`, `startSwapChain` vs `parse_memo`). Standardizing to one convention would improve readability.
- **Dead code removal**: The `is_account_open` check in `on_transfer` is commented out. Either re-enable it or remove it entirely.
- **Error message consistency**: Error messages follow the pattern `get_self().to_string()+" error: ..."` which is good, but could be simplified with a helper macro.

### Operations

- **Admin actions**: Add actions for pausing/unpausing the contract, updating the fee, and updating the discard set — all gated behind a multi-sig or admin authority.
- **Event logging**: Emit structured events (e.g. via `print` or a logging table) for each completed swap with details like route taken, input/output amounts, and fee collected. This would help with analytics and debugging.
