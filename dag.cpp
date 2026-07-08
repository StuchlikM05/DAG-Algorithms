/**
 * @file dag.cpp
 * @brief Implementace funkcí pro manipulaci s grafy a běh Kahnova algoritmu.
 */

#include "DAG.h"
#include <iostream>
#include <stack>
#include <fstream>
#include <map>

void addEdge(vector<vector<int>>& graph, int source, int destination) {
	graph[source].push_back(destination);
}

void mainAlgorithm(vector<vector<int>>& graph, int v, vector<int>& IdxToId) {
	vector<int>counter(v, 0);
	int edgecounter = 0;

	for (int source = 0; source < v; source++) {
		for (int neighbour : graph[source]) {
			counter[neighbour]++;
			edgecounter++;
		}
	}

	/*
	 * IMPLEMENTACE KAHNOVA ALGORITMU
	 * ------------------------------
	 * Tento blok kódu byl vytvořen na základě pseudokódu z Wikipedie.
	 * Zdroj: https://en.wikipedia.org/wiki/Topological_sorting#Kahn's_algorithm
	 * Datum citace: 27. 4. 2026
	 * * Logika s počítáním hran (counter) byla přidána navíc pro potřeby zadání.
	 */

	stack<int> stack;
	vector<int> sorted;
	int count = 0;

	for (int i = 0; i < v; i++) {
		if (counter[i] == 0) {
			stack.push(i);
		}
	}

	while (!stack.empty()) {
		int current = stack.top();
		stack.pop();
		sorted.push_back(current);

		for (int neighbours : graph[current]) {
			counter[neighbours]--;
			if (counter[neighbours] == 0) {
				stack.push(neighbours);
			}
		}
		count++;
	}

	int completeDAG = v * (v - 1) / 2;
	int completedagCounter = 0;


	ofstream Myfile("Kompletni_DAG.txt");

	cout << "Pocet vrcholu: " << v << " pocet hran: " << edgecounter << endl;

	if (count == v) {
		cout << "Graph je DAG!" << endl;

		for (int i = 0; i < v; i++) {
			for (int j = i + 1; j < v; j++) {
				Myfile << IdxToId[sorted[i]] << " " << IdxToId[sorted[j]] << endl;
				completedagCounter += 1;
				
			}
		}

		cout << "Kompletni DAG by mel: " << completeDAG << " hran" << endl;
		cout << "Kompletni DAG ma: " << count << " vrcholu a " << completedagCounter << " hran." << endl;
	}
	else {
		cout << "Graf neni DAG!" << endl;
	}

	Myfile.close();
}