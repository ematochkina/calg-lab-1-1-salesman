#include "Graph.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <sstream>
#include <algorithm>

void BestCycle::OutputCostAndCycle()
{
	if (found)
	{
		std::cout << "Cost: " << cost << std::endl;
		if (path.size() > 0)
		{
			std::cout << "Path: ";
			for (size_t i = 0; i < path.size(); i++)
			{
				std::cout << path[i] + 1 << " - ";
			}
			std::cout << path[0] + 1 << std::endl;
		}
	}
	else
	{
		std::cout << "Cycle not found." << std::endl;
	}
}

void Graph::Clear()
{
	m_size = 0;
	m_isSymmetric = true;
	if (!m_adjacencyMatrix.empty())
	{
		m_adjacencyMatrix.clear();
	}
}

bool Graph::LoadFromFile(const std::string& fileName)
{
	Clear();

	std::ifstream file(fileName);
	if (!file.is_open()) {
		std::cout << "Failed to open file: " << fileName << "." << std::endl;
		return false;
	}

	file >> m_size;
	if (file.fail() || m_size <= 0 || m_size > MAX_VERTICE_COUNT_FROM_FILE) {
		std::cout << "Incorrect matrix size." << std::endl;
		Clear();
		return false;
	}

	file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	m_adjacencyMatrix.reserve(m_size);
	std::string line;
	for (size_t i = 0; i < m_size; i++)
	{
		if (!std::getline(file, line))
		{
			std::cout << "Not enough rows in matrix: " << i << " of " << m_size  << "." << std::endl;
			Clear();
			return false;
		}

		std::vector<int> row;
		row.reserve(m_size);

		std::istringstream iss(line);
		for (size_t j = 0; j < m_size; j++)
		{
			int value;
			if (!(iss >> value))
			{
				std::cout << "Incorrect place in row " << i + 1
					<< ", columns " << j + 1 << "." << std::endl;
				Clear();
				return false;
			}

			if (!value && i != j)
			{
				value = NO_WAY;
			}

			row.push_back(value);

			if (m_isSymmetric && i > j && value != m_adjacencyMatrix[j][i])
			{
				m_isSymmetric = false;
			}
		}
		m_adjacencyMatrix.push_back(std::move(row));
	}
	return true;
}

void Graph::Geterate(size_t n)
{
	Clear();

	m_size = n;
	m_adjacencyMatrix.reserve(m_size);
	for (size_t i = 0; i < m_size; i++)
	{
		std::vector<int> row;
		row.reserve(m_size);
		for (size_t j = 0; j < m_size; j++)
		{
			const int value = i == j ? 0 : 1;
			row.push_back(value);
		}
		m_adjacencyMatrix.push_back(std::move(row));
	}
}

int Graph::GetCycleCost(const std::vector<size_t>& path)const
{
	int cost = 0;
	for (size_t i = 0; i < m_size - 1; i++)
	{
		const size_t from = path[i];
		const size_t to = path[i + 1];
		const int currentCost = m_adjacencyMatrix[from][to];
		if (currentCost == INT_MAX)
		{
			return INT_MAX;
		}
		cost += currentCost;
	}
	const int backCost = m_adjacencyMatrix[path[m_size - 1]][path[0]];
	return backCost < INT_MAX ? cost + backCost : INT_MAX;
}

BestCycle Graph::FindMinimumCostCycle()const
{
	BestCycle cycle;

	if (m_size < 2)
	{
		std::cout << "The graph has less than two vertices." << std::endl;
		return cycle;
	}

	if (m_isSymmetric && m_size == 2)
	{
		std::cout << "The undirected graph has less than three vertices." << std::endl;
		return cycle;
	}

	if (m_size > 12)
	{
		std::cout << "Finding a solution for a graph with more than 12 vertices "
			<< "using the brute-force permutation method takes a long time. " 
			<< "You can view the statistics by running the program with the -s flag. "
			<< "Choose a different algorithm.\n";
		return cycle;
	}

	std::vector<size_t> path(m_size);
	for (size_t i = 0; i < m_size; i++)
	{
		path[i] = i;
	}

	do
	{
		//if (m_isSymmetric && path[1] > path[m_size - 1])
		//{
		//	continue;
		//}
		const int currentCost = GetCycleCost(path);
		if (currentCost < cycle.cost)
		{
			cycle.found = true;
			cycle.cost = currentCost;
			cycle.path = path;
		}
	} while (std::next_permutation(path.begin(), path.end()));
	// std::next_permutation(path.begin() + 1, path.end())

	return cycle;
}