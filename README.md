# agxx

`agxx` is a C++23 library for running strategy instances in portfolios. A
portfolio contains named strategy runners, each with its own configuration;
the same strategy object can be reused with different configurations.

`DatabaseService` and `ExecutionService` are injectable interfaces that report
failures with `std::expected`. The demo uses temporary mock adapters and
placeholder strategies.

## Temporary components

- `MockDatabase` in `apps/portfolio_demo/mock_adapters.hpp`: replace with the database
  service adapter.
- `MockExecutionService` in `apps/portfolio_demo/mock_adapters.hpp`: replace with an
  adapter for the selected trading API.
- `DemoStrategy` in `apps/portfolio_demo/main.cpp`: replace with a real strategy.
- `NoOpStrategy` in `include/agxx-temp/strategies/no_op_strategy.hpp`: replace with
  a real strategy or remove when the strategy set is defined.

## Build and test

Install Conan 2 and configure a Conan profile for your compiler, then from the
repository root run:

```sh
conan install . --output-folder=build --build=missing -s build_type=Debug
cmake --workflow --preset conan-debug
```

Run the `agxx_portfolio_demo` executable produced by the build to see the same
strategy run with two separate configurations and mock executions persisted
back to the mock database. Application sources are under `apps/`; the public
library headers and implementation are under `include/agxx-temp/` and
`src/praxis/src/`.

## Integration

Implement `Strategy::generate_orders` for a strategy and add a
`StrategyRunner` with a unique id and configuration to a `Portfolio`. Supply
implementations of `DatabaseService` and `ExecutionService` to
`PortfolioRunner`; each run loads market data once, executes every generated
order, and persists the executions. Check the returned `std::expected` for
service errors.
