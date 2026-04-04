#pragma once

// ─── Core abstractions ────────────────────────────────────────────────────────
#include "ga_pkg/Chromosome.hpp"
#include "ga_pkg/GAProblem.hpp"
#include "ga_pkg/GAfacade.hpp"
#include "ga_pkg/Unit.hpp"

// ─── Selection ────────────────────────────────────────────────────────────────
#include "ga_pkg/strategies/selection/SelectionStrategy.hpp"
#include "ga_pkg/strategies/selection/RankSelection.hpp"
#include "ga_pkg/strategies/selection/TournamentSelection.hpp"

// ─── Crossover ────────────────────────────────────────────────────────────────
#include "ga_pkg/strategies/crossover/CrossoverStrategy.hpp"
#include "ga_pkg/strategies/crossover/SinglePointCrossover.hpp"
#include "ga_pkg/strategies/crossover/TwoPointCrossover.hpp"
#include "ga_pkg/strategies/crossover/UniformCrossover.hpp"

// ─── Mutation ─────────────────────────────────────────────────────────────────
#include "ga_pkg/strategies/mutation/MutationStrategy.hpp"
#include "ga_pkg/strategies/mutation/InversionMutation.hpp"
#include "ga_pkg/strategies/mutation/RandomReplacementMutation.hpp"
