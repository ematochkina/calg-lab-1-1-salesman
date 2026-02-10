// Задача коммивояжёра. 
// Для графа, заданного матрицей смежности найти
// гамильтонов цикл минимальной суммарной стоимости.
// Решить задачу для N = 10, N = 15, где N - количество 
// вершин в графе. Оценить время работы программы для входа 
// N = 20 и N = 50.
// Порождение перестановок вершин для поиска гамильтонова цикла
// провести алгоритмом Нарайаны.

#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <string>
#include "Graph.h"

enum class Mode
{
	Unknown,
	Help,
	InputFile,
	InputFileWithTime,
	Statistic,
};

Mode DefineMode(int argc, char* argv[])
{
	auto hasTxtExtension = [](const char* filename) -> bool {
		if (!filename)
		{
			return false;
		}
		size_t len = std::strlen(filename);
		return len >= 4 && std::strcmp(filename + len - 4, ".txt") == 0;
	};

	if (argc == 2)
	{
		if (std::strcmp(argv[1], "-h") == 0)
		{
			return Mode::Help;
		}

		if (std::strcmp(argv[1], "-s") == 0)
		{
			return Mode::Statistic;
		}

		const char* filename = argv[1];
		size_t len = std::strlen(filename);
		return hasTxtExtension(argv[1]) ? Mode::InputFile : Mode::Unknown;
	}
	
	if (argc == 3 && std::strcmp(argv[2], "-t") == 0)
	{
		return hasTxtExtension(argv[1]) ? Mode::InputFileWithTime : Mode::Unknown;
	}

	return Mode::Unknown;
}

void PrintHelper()
{
	std::cout << "<input-file-name.txt> [-t]\n"
		<< "    Find a Hamiltonian cycle of minimum total cost\n"
		<< "      for graph from <input-file-name.txt> file.\n"
		<< "    With \"- t\" output the elapsed time.\n"
		<< "-s\n"
		<< "    Output statistics for the number of vertices n = 5, 10..15, 20, 50, 100.\n"
		<< "-h\n"
		<< "    Help.\n";
}

std::string GetFormatedTime(double milliseconds)
{
	std::stringstream ss;
	if (milliseconds < 1000)
	{
		ss << std::fixed << std::setprecision(2) << milliseconds << " ms";
		return ss.str();
	}

	const double seconds = milliseconds / 1000.0;
	if (seconds < 60)
	{
		ss << std::fixed << std::setprecision(2) << seconds << " sec";
		return ss.str();
	}

	const double minutes = seconds / 60.0;
	if (minutes < 60)
	{
		ss << std::fixed << std::setprecision(2) << minutes << " min";
		return ss.str();
	}

	const double hours = minutes / 60.0;
	if (hours < 24)
	{
		ss << std::fixed << std::setprecision(2) << hours << " hours";
		return ss.str();
	}

	const double days = hours / 24.0;
	if (days < 365)
	{
		ss << std::fixed << std::setprecision(2) << days << " days";
		return ss.str();
	}

	const double years = days / 365.0;
	if (years < 1000)
	{
		ss << std::fixed << std::setprecision(2) << years << " years";
		return ss.str();
	}

	const double kyears = years / 1000.0;
	if (kyears < 1000)
	{
		ss << std::fixed << std::setprecision(2) << kyears << " kyr";
		return ss.str();
	}

	const double myears = kyears / 1000.0;
	if (myears < 1000)
	{
		ss << std::fixed << std::setprecision(2) << myears << " myr";
		return ss.str();
	}

	const double byears = myears / 1000.0;
	if (byears < 20)
	{
		ss << std::fixed << std::setprecision(2) << byears << " byr";
		return ss.str();
	}

	const double byAgeOfEarth = byears / 4.54;
	const double byAgeOfUniverse = byears / 13.8;
	ss << std::scientific << std::setprecision(2) << byAgeOfEarth << " ages of the Earth and "
		<< byAgeOfUniverse << " ages of the Universe";
	return ss.str();
}

int main(int argc, char* argv[]) {

	const Mode mode = DefineMode(argc, argv);
	if (mode == Mode::Unknown)
	{
		std::cout << "Unknown format. Expected format:\n";
		PrintHelper();
		return 1;
	}

	if (mode == Mode::Help)
	{
		PrintHelper();
		return 0;
	}

	if (mode == Mode::InputFile || mode == Mode::InputFileWithTime)
	{
		Graph graph;
		if (!graph.LoadFromFile(argv[1]))
		{
			return 1;
		}

		auto start = std::chrono::high_resolution_clock::now();
		BestCycle cycle = graph.FindMinimumCostCycle();
		auto end = std::chrono::high_resolution_clock::now();

		cycle.OutputCostAndCycle();
		if (mode == Mode::InputFileWithTime)
		{
			std::chrono::duration<double, std::milli> elapsed = end - start;
			std::cout << "Elapsed time: " << elapsed.count() << " ms" << std::endl;
		}
		
		return 0;
	}

	std::cout << "Statistic:\n";

	Graph graph5Vertices;
	graph5Vertices.Geterate(5);
	auto start = std::chrono::high_resolution_clock::now();
	BestCycle cycle = graph5Vertices.FindMinimumCostCycle();
	auto end = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double, std::milli> elapsed = end - start;
	const double duration5Vertices = elapsed.count();
	double permutations5Vertices = std::tgamma(6);
	//double permutations5Vertices = std::tgamma(5) / 2.0;

	std::vector<size_t> sizes = { 5, 10, 11, 12, 13, 14, 15, 20, 50, 100 };
	for (auto& size: sizes)
	{
		double milliseconds = std::tgamma(size + 1) * duration5Vertices / permutations5Vertices;
		//double milliseconds = std::tgamma(size) / 2.0 * duration5Vertices / permutations5Vertices;
		std::cout << "N = " << std::setw(4) << size 
			<< "    time = " << GetFormatedTime(milliseconds) 
			<< std::endl;
	}

    return 0;
}