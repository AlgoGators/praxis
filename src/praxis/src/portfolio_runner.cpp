#include <agxx-temp/portfolio_runner.hpp>

#include <utility>

namespace agxx
{

std::expected<std::vector<Execution>, ServiceError> PortfolioRunner::run(
    const Portfolio& portfolio)
{
    auto loaded_data = database_.load_market_data();
    if (!loaded_data)
    {
        return std::unexpected(loaded_data.error());
    }
    const MarketData& market_data = *loaded_data;
    std::vector<Execution> executions;

    for (const StrategyRunner& runner : portfolio.strategies)
    {
        if (!runner.strategy)
        {
            return std::unexpected(ServiceError{"portfolio strategy runner has no strategy"});
        }

        for (Order order : runner.strategy->generate_orders(market_data, runner.config))
        {
            order.strategy_id = runner.id;
            auto execution = execution_service_.execute(order, market_data);
            if (!execution)
            {
                return std::unexpected(execution.error());
            }
            executions.push_back(std::move(*execution));
        }
    }

    auto saved = database_.save_executions(executions);
    if (!saved)
    {
        return std::unexpected(saved.error());
    }
    return executions;
}

}
