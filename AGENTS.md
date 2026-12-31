# AGENTS.md

## Purpose

Praxis is the AlgoGators trading engine. It is responsible for running strategies, processing market data, managing portfolios and risk, generating orders, and coordinating execution.

Praxis is an application, not a general-purpose quantitative library. It uses `agxx` for reusable mathematical and quantitative algorithms.

## Responsibilities

Praxis owns:

- **Strategy management:** Loading, configuring, starting, stopping, and evaluating strategy instances.
- **Market data processing:** Receiving market data and distributing it to active strategies.
- **Signal handling:** Translating strategy outputs into target positions or trading decisions.
- **Portfolio management:** Tracking positions, holdings, balances, and exposure.
- **Risk management:** Validating decisions against configurable risk limits before execution.
- **Order management:** Creating orders, tracking their lifecycle, handling cancellations, and processing fills.
- **Execution:** Coordinating exchange or broker adapters and handling execution results.
- **Application interfaces:** Exposing functionality through APIs and publishing relevant trading events.

## Application Boundaries

Praxis must remain independent of other AlgoGators applications except through explicit interfaces.

- **agxx:** Provides reusable math, indicators, signals, data transformations, and quantitative algorithms. Praxis depends on agxx; agxx must never depend on Praxis.
- **Relay:** Owns external market data ingestion and distribution. Praxis consumes market data; it does not own the ingestion pipeline.
- **Pacemaker:** Owns historical backtesting and strategy testing. Praxis focuses on live and simulated execution.
- **Forge:** Owns research and experimentation. Praxis runs configured strategies rather than serving as a research environment.
- **Conductor:** Owns the quantitative trader dashboard. Praxis exposes the data and operations it needs.
- **Ledger:** Owns the investor-facing, read-only dashboard. Praxis publishes relevant portfolio and performance information.

Do not duplicate responsibilities belonging to these applications.

## Architecture

Organize Praxis into clear layers:

- **Domain:** Core trading concepts and business rules, including strategies, portfolios, positions, orders, executions, and risk limits.
- **Application:** Coordinates use cases and workflows, including strategy management, execution coordination, portfolio management, and risk validation.
- **Infrastructure:** Implements external dependencies, including databases, exchange adapters, market data adapters, and messaging.
- **Transport:** Exposes application functionality through REST, WebSocket, or other communication protocols.

### Dependency Rules

- Domain logic must not depend on infrastructure or transport implementations.
- Application logic coordinates domain behavior without depending on specific external services.
- Infrastructure implements interfaces defined by the domain or application layers.
- Transport handlers must remain thin and delegate work to application services.
- Avoid circular dependencies.
- Keep external dependencies behind explicit interfaces.

## Trading Rules

- A strategy signal is not an order.
- Strategies should produce decisions or target positions; execution logic determines the orders required to reach them.
- Risk validation must occur before an order is submitted.
- Order state must be tracked explicitly.
- Never assume an order was rejected or accepted solely because a request timed out.
- Handle partial fills, rejected orders, cancellations, and duplicate events.
- Design order submission to be idempotent where possible.
- Keep portfolio state consistent with confirmed execution updates, not merely strategy intentions.
- Support a paper/simulated execution adapter independently of real exchange integrations.

## Technology and Conventions

- Use **C++23**.
- Use **CMake** as the build system and support Ninja.
- Prefer standard library facilities over custom abstractions.
- Use `agxx` for reusable quantitative functionality.
- Use `toml++` or the established project configuration format for configuration.
- Use `spdlog` or the established logging solution.
- Use PostgreSQL for durable application state when persistence is required.
- Keep networking, messaging, and database dependencies out of domain logic.
- Introduce frameworks and dependencies only when they solve a concrete problem.
- Use **C++23** modern libraries like `print`, `optional`, and `expected`.

## Development Principles

### Test First

Tests are mandatory for new functionality.

1. Define the expected behavior and public interface.
2. Write tests before implementing the functionality.
3. Verify that the tests fail for the expected reason.
4. Implement the minimum required functionality.
5. Run the relevant tests and the full test suite.

Tests should cover normal operation, boundary conditions, invalid input, and failure scenarios.

### Implementation

- Prefer small, cohesive components with explicit responsibilities.
- Favor composition over deep inheritance hierarchies.
- Use dependency injection through constructors or explicit interfaces where appropriate.
- Keep domain logic deterministic and independently testable.
- Avoid unnecessary global state and shared mutable state.
- Make state transitions explicit.
- Handle errors deliberately; do not silently ignore failures.
- Avoid premature concurrency and distributed-system abstractions.
- Optimize only after profiling demonstrates a need.

### API Design

- Public interfaces should be small, explicit, and stable.
- Use strong types for important domain concepts rather than ambiguous primitives.
- Distinguish commands, events, and queries.
- Avoid exposing internal implementation details through application interfaces.
- Document ownership, lifetime, error behavior, and concurrency expectations.

## Reliability and Observability

- Log important trading decisions and execution state transitions.
- Include sufficient context to trace an order from strategy decision to final execution.
- Never log secrets, credentials, or sensitive account information.
- Treat external services as unreliable.
- Implement explicit timeouts and error handling around external operations.
- Preserve enough state to recover from interruptions and reconcile with external execution systems.
- Do not introduce distributed execution or multiple active order-processing instances without a clear ownership and duplicate-execution strategy.

## Scope Discipline

Build the smallest complete implementation that satisfies the requirement.

Do not introduce:

- Unnecessary microservices or distributed workers.
- Kafka, Redis, or gRPC without a concrete requirement.
- Generic frameworks for hypothetical future use cases.
- Strategy registries or plugin systems before they are needed.
- Exchange-specific logic inside the domain layer.
- Backtesting or research functionality that belongs in Pacemaker or Forge.
- Quantitative algorithms that already belong in agxx.

When requirements are ambiguous, inspect the existing codebase, identify the relevant architectural boundary, and propose a minimal design before making broad changes.

## Definition of Done

A feature is complete when:

- Its responsibilities are within Praxis's scope.
- Its interfaces respect the architectural boundaries.
- Tests cover expected behavior and relevant failure cases.
- The project builds successfully.
- Existing tests continue to pass.
- Errors and important state transitions are observable.
- Documentation and configuration examples are updated when necessary.
