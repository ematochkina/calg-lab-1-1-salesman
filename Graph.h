#pragma once

#include <vector>
#include <string>

using Matrix = std::vector<std::vector<int>>;

struct BestCycle
{
	bool found = false;
	int cost = INT_MAX;
	std::vector<size_t> path;

	void OutputCostAndCycle();
};

class Graph
{
public:
	bool LoadFromFile(const std::string& fileName);

	void Geterate(size_t n);

	BestCycle FindMinimumCostCycle()const;

private:
	void Clear();

	int GetCycleCost(const std::vector<size_t>& path)const;

	const int NO_WAY = INT_MAX;
	const std::string NO_WAY_VIEW = "-";
	const size_t MAX_VERTICE_COUNT_FROM_FILE = 15;

	Matrix m_adjacencyMatrix;
	size_t m_size = 0;
	bool m_isSymmetric = true;
};