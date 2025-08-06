#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <unordered_set>

using std::vector;

const double crossoverProbability = 0.6;
const double mutationProbability = 0.1;

vector<vector<int>> createPopulation(int populationSize, int numVertices, std::mt19937 &gen)
{
    vector<vector<int>> population;

    for (int i = 0; i < populationSize; ++i) {
        vector<int> individ(numVertices);
        for (int j = 0; j < numVertices; ++j) {
            individ[j] = j;
        }
        std::shuffle(individ.begin() + 1, individ.end(), gen);
        population.push_back(individ);
    }

    return population;
}

int fitnessFunction(const vector<vector<int>> &graph, const vector<int> &individ)
{
    int weight = 0;
    for (int i = 0; i < individ.size() - 1; ++i) {
        int from = individ[i];
        int to = individ[i + 1];
        weight += graph[from][to];
    }

    return weight;
}

void tournamentSelection(const vector<vector<int>> &graph, vector<vector<int>> &population, int tournamentSize, std::mt19937 &gen)
{
    vector<vector<int>> newPopulation;
    std::uniform_int_distribution<int> dist(0, population.size() - 1);

    auto compare = [&graph](const vector<int> &individ_1, const vector<int> &individ_2)
    {
        return (fitnessFunction(graph, individ_1) < fitnessFunction(graph, individ_2));
    };

    vector<vector<int>> tournament;
    for (int i = 0; i < population.size(); ++i) {
        tournament.clear();
        for (int j = 0; j < tournamentSize; ++j) {
            tournament.push_back(population[dist(gen)]);
        }

        newPopulation.push_back(*std::min_element(tournament.begin(), tournament.end(), compare));
    }

    population = std::move(newPopulation);
}

vector<int> crossover(const vector<int> &parent_1, const vector<int> &parent_2, std::mt19937 &gen)
{
    const int size = parent_1.size();
    vector<int> child(size, -1);
    child[0] = 0;

    std::uniform_int_distribution<int> dist(1, size - 1);
    int cp1 = dist(gen);
    int cp2 = dist(gen);
    if (cp1 > cp2) std::swap(cp1, cp2);

    std::unordered_set<int> usedGenes {0};
    for (int i = cp1; i <= cp2; ++i) {
        child[i] = parent_1[i];
        usedGenes.insert(parent_1[i]);
    }

    int childPos = 1;
    for (int gene : parent_2) {
        if (childPos == cp1) childPos = cp2 + 1;
        if (gene != 0 && usedGenes.count(gene) == 0) {
            while(childPos < size && child[childPos] != -1) {
                ++childPos;
            }
            if (childPos < size) {
                child[childPos] = gene;
                usedGenes.insert(gene);
            }
        }
    }

    return child;
}

void crossoverPopulation(vector<vector<int>> &population, double crossoverProbability, std::mt19937 &gen)
{
    vector<vector<int>> newPopulation;
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    for (int i = 0; i < population.size(); i += 2) {
        if (i + 1 >= population.size()) {
            newPopulation.push_back(population[i]);
            break;
        }

        if (dist(gen) < crossoverProbability) {
            vector<int> child_1 = crossover(population[i], population[i + 1], gen);
            vector<int> child_2 = crossover(population[i + 1], population[i], gen);

            newPopulation.push_back(std::move(child_1));
            newPopulation.push_back(std::move(child_2));
        } else {
            newPopulation.push_back(population[i]);
            newPopulation.push_back(population[i + 1]);
        }
    }

    population = std::move(newPopulation);
}

void mutate(vector<int> &individ, std::mt19937 &gen)
{
    std::uniform_int_distribution<int> dist(1, individ.size() - 1);

    int pos1 = dist(gen);
    int pos2 = dist(gen);

    while (pos2 == pos1) {
        pos2 = dist(gen);
    }

    std::swap(individ[pos1], individ[pos2]);
}

void mutatePopulation(vector<vector<int>> &population, double mutationRate, std::mt19937 &gen)
{
    std::uniform_real_distribution<double> rate_dist(0.0, 1.0);

    for (auto &individ : population) {
        if (rate_dist(gen) < mutationRate) {
            mutate(individ, gen);
        }
    }
}

int main()
{
    const int INF = 10000;

    vector<vector<int>> graf = {
        {0, 44, 46, 32, 37, INF},
        {44, 0, 45, INF, INF, 30},
        {46, 45, 0, INF, 15, INF},
        {32, INF, INF, 0, 22, 17},
        {37, INF, 15, 22, 0, 35},
        {INF, 30, INF, 17, 35, 0}
    };

    std::random_device rd;
    std::mt19937 gen(rd());

    int populationSize = 70;
    int numVertices = graf.size();
    int tournamentSize = 5;
    int numEpochs = 10;

    vector<vector<int>> population = createPopulation(populationSize, numVertices, gen);

    std::cout << "=== Начальная популяция ===" << std::endl;
    for (size_t i = 0; i < population.size(); ++i) {
        std::cout << "Особь " << i+1 << ": [";
        for (int city : population[i]) {
            std::cout << city << " ";
        }
        std::cout << "\b] Вес: " << fitnessFunction(graf, population[i]) << std::endl;
    }

    for (int epoch = 0; epoch < numEpochs; ++epoch) {
        std::cout << "\n=== Эпоха " << epoch+1 << " ===" << std::endl;

        tournamentSelection(graf, population, tournamentSize, gen);
        std::cout << "\nПосле турнирного отбора:" << std::endl;
        for (size_t i = 0; i < population.size(); ++i) {
            std::cout << "Отобр. " << i+1 << ": [";
            for (int city : population[i]) {
                std::cout << city << " ";
            }
            std::cout << "\b] Вес: " << fitnessFunction(graf, population[i]) << std::endl;
        }

        crossoverPopulation(population, crossoverProbability, gen);
        std::cout << "\nПосле скрещивания:" << std::endl;
        for (size_t i = 0; i < population.size(); ++i) {
            std::cout << "Потомок " << i+1 << ": [";
            for (int city : population[i]) {
                std::cout << city << " ";
            }
            std::cout << "\b] Вес: " << fitnessFunction(graf, population[i]) << std::endl;
        }

        mutatePopulation(population, mutationProbability, gen);
        std::cout << "\nПосле мутации:" << std::endl;
        for (size_t i = 0; i < population.size(); ++i) {
            std::cout << "Мутир. " << i+1 << ": [";
            for (int city : population[i]) {
                std::cout << city << " ";
            }
            std::cout << "\b] Вес: " << fitnessFunction(graf, population[i]) << std::endl;
        }

        auto best_it = std::min_element(population.begin(), population.end(),
                                        [&graf](const auto& a, const auto& b) {
                                            return fitnessFunction(graf, a) < fitnessFunction(graf, b);
                                        });

        std::cout << "\nЛучшая особь эпохи: [";
        for (int city : *best_it) {
            std::cout << city << " ";
        }
        std::cout << "\b] с весом " << fitnessFunction(graf, *best_it) << std::endl;
    }

    auto best_it = std::min_element(population.begin(), population.end(),
                                    [&graf](const auto& a, const auto& b) {
                                        return fitnessFunction(graf, a) < fitnessFunction(graf, b);
                                    });

    std::cout << "\n=== Финальный результат ===" << std::endl;
    std::cout << "Лучший найденный маршрут: [";
    for (int city : *best_it) {
        std::cout << city << " ";
    }
    std::cout << "\b] с общим весом " << fitnessFunction(graf, *best_it) << std::endl;

    return 0;
}
