# agxx

`agxx` is a C++17 library for running strategy instances in portfolios. A
portfolio contains named strategy runners, each with its own configuration;
the same strategy object can be reused with different configurations.

`DatabaseService` and `ExecutionService` are injectable interfaces. The
`MockDatabase` and `MockExecutionService` adapters provide an in-memory example
that can be replaced by database and trading API integrations. `NoOpStrategy`
is a compileable starting point for strategies that are not implemented yet.

## Build and test

Install Conan 2 and configure a Conan profile for your compiler, then from the
repository root run:

```sh
conan install . --output-folder=build --build=missing -s build_type=Debug
cmake --preset conan-debug
cmake --build --preset conan-debug
ctest --preset conan-debug
```

Run the `agxx_portfolio_demo` executable produced by the build to see the same
strategy run with two separate configurations and mock executions persisted
back to the mock database.

## Integration

Implement `Strategy::generate_orders` for a strategy and add a
`StrategyRunner` with a unique id and configuration to a `Portfolio`. Supply
implementations of `DatabaseService` and `ExecutionService` to
`PortfolioRunner`; each run loads market data once, executes every generated
order, and persists the executions.
