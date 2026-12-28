#include <format>
#include <iostream>
#include <memory>
#include <vector>

#include <agxx/mock_adapters.hpp>
#include <agxx/strategies/no_op_strategy.hpp>

namespace
{

// TODO: Replace with a real strategy implementation.
class DemoStrategy final : public agxx::Strategy
{
public:
    std::vector<agxx::Order> generate_orders(const agxx::MarketData& market_data,
                                             const agxx::StrategyConfig& config) const override
    {
        if (market_data.quotes.empty())
        {
            return {};
        }

        const auto quantity = config.find("quantity");
        if (quantity == config.end() || quantity->second == 0.0)
        {
            return {};
        }
        return {{"", market_data.quotes.front().symbol, quantity->second}};
    }
};

} // namespace

int main()
{
    agxx::MockDatabase database({{{"DEMO", 100.0}}});
    agxx::MockExecutionService execution_service;
    auto strategy = std::make_shared<DemoStrategy>();
    agxx::Portfolio portfolio{
        "demo",
        {{"small-position", strategy, {{"quantity", 1.0}}},
         {"large-position", strategy, {{"quantity", 3.0}}},
         {"placeholder", std::make_shared<agxx::NoOpStrategy>(), {}}}};

    agxx::PortfolioRunner runner(database, execution_service);
    const auto executions = runner.run(portfolio);
    if (!executions)
    {
        std::cerr << std::format("Portfolio run failed: {}\n", executions.error().message);
        return 1;
    }
    for (const auto& execution : *executions)
    {
        std::cout << std::format("{}: {} {} @ {}\n", execution.strategy_id,
                                 execution.quantity, execution.symbol, execution.price);
    }
}
