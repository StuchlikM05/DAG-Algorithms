/**
 * @file main.cpp
 * @brief Hlavní vstupní bod programu pro načítání dat a spouštění výpočtů.
 */

#include <iostream>
#include <fstream>
#include <set>
#include <map>
#include "DAG.h"

using namespace std;

/**
 * @brief Hlavní funkce programu.
 * * Zajišťuje otevření textového souboru, dynamické načtení hran grafu,
 * zjištění celkového počtu vrcholů, nafouknutí paměti grafu a spuštění
 * hlavního ověřovacího algoritmu.
 * * @return Vrací 0 při úspěšném dokončení programu, nebo 1 pokud selže čtení souboru.
 */
int main() {

	vector<vector<int>> graph;
	vector<int> num1;
	vector<int> num2;

	ifstream f("SmallDAG2.txt");

	int cislo1, cislo2;
	int rows = 0;
	set<int> unique_nodes;

	if (f.fail()) {
		cout << "Chyba při otevíraní souboru!" << endl;
		return 1;
	}

	/*
	 * NAČÍTÁNÍ DAT ZE SOUBORU
	 * -----------------------
	 * Následující způsob iterativního čtení dat z textového souboru do proměnných
	 * (pomocí operátoru >> uvnitř while smyčky) je inspirován řešením z repozitáře FileIO.
	 * Autor: Vinayak-D. URL: https://github.com/Vinayak-D/FileIO/blob/master/Calculation.cpp
	 * Kód byl upraven pro potřeby našeho zadání (načítání dvou celých čísel současně
	 * a jejich ukládání do pomocných vektorů num1 a num2).
	 */

	while (f >> cislo1 >> cislo2) {
		num1.push_back(cislo1);
		num2.push_back(cislo2);

		unique_nodes.insert(cislo1);
		unique_nodes.insert(cislo2);

		rows++;
	}
	f.close();

	if (rows == 0) {
		return 0;
	}

	int v = unique_nodes.size();

	map<int, int> IdToIdx;
	vector<int>IdxToId(v);

	int currentIndex = 0;

	for (int originalID : unique_nodes) {
		IdToIdx[originalID] = currentIndex;
		IdxToId[currentIndex] = originalID;
		currentIndex++;
	}

	graph.resize(v);

	for (int i = 0; i < rows; i++) {
		addEdge(graph, IdToIdx[num1[i]], IdToIdx[num2[i]]);
		
	}

	mainAlgorithm(graph, v, IdxToId);

	return 0;
}