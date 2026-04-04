#pragma once

enum class SelectionStrategy { Tournament, Rank };
enum class CrossoverStrategy { SinglePoint, TwoPoint, Uniform };
enum class MutationStrategy  { RandomReplacement, Inversion };

struct ProcessConfig {
    SelectionStrategy selectionStrategy = SelectionStrategy::Tournament;
    CrossoverStrategy crossoverStrategy = CrossoverStrategy::SinglePoint;
    MutationStrategy  mutationStrategy  = MutationStrategy::RandomReplacement;

    int    selectionSize  = 0;     // 0 = half of input population
    int    tournamentSize = 2;
    double mutationRate   = 0.01;
};
