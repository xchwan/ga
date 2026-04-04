#pragma once

// ─── Core abstractions ────────────────────────────────────────────────────────
#include "Chromosome.hpp"
#include "GeneticAlgorithm.hpp"
#include "Unit.hpp"

// ─── Selection ────────────────────────────────────────────────────────────────
#include "strategies/selection/SelectionStrategy.hpp"
#include "strategies/selection/RankSelection.hpp"
#include "strategies/selection/TournamentSelection.hpp"

// ─── Crossover ────────────────────────────────────────────────────────────────
#include "strategies/crossover/CrossoverStrategy.hpp"
#include "strategies/crossover/SinglePointCrossover.hpp"
#include "strategies/crossover/TwoPointCrossover.hpp"
#include "strategies/crossover/UniformCrossover.hpp"

// ─── Mutation ─────────────────────────────────────────────────────────────────
#include "strategies/mutation/MutationStrategy.hpp"
#include "strategies/mutation/InversionMutation.hpp"
#include "strategies/mutation/RandomReplacementMutation.hpp"
