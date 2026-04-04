#pragma once

// ─── Core abstractions ────────────────────────────────────────────────────────
#include "ga/Chromosome.hpp"
#include "ga/GeneticAlgorithm.hpp"
#include "ga/Unit.hpp"

// ─── Selection ────────────────────────────────────────────────────────────────
#include "ga/strategies/selection/SelectionStrategy.hpp"
#include "ga/strategies/selection/RankSelection.hpp"
#include "ga/strategies/selection/TournamentSelection.hpp"

// ─── Crossover ────────────────────────────────────────────────────────────────
#include "ga/strategies/crossover/CrossoverStrategy.hpp"
#include "ga/strategies/crossover/SinglePointCrossover.hpp"
#include "ga/strategies/crossover/TwoPointCrossover.hpp"
#include "ga/strategies/crossover/UniformCrossover.hpp"

// ─── Mutation ─────────────────────────────────────────────────────────────────
#include "ga/strategies/mutation/MutationStrategy.hpp"
#include "ga/strategies/mutation/InversionMutation.hpp"
#include "ga/strategies/mutation/RandomReplacementMutation.hpp"
