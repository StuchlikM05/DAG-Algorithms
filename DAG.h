/**
 * @file DAG.h
 * @brief Hlavičkový soubor obsahující deklarace funkcí pro práci s orientovanými grafy (DAG).
 */

#pragma once
#include <vector>

using namespace std;

/**
 * @brief Přidá orientovanou hranu do grafu.
 * * Funkce vloží cílový uzel do seznamu sousednosti zdrojového uzlu.
 * * @param graph Odkaz na graf reprezentovaný jako seznam sousednosti (vektor vektorů).
 * @param source Počáteční uzel (zdroj) hrany.
 * @param destination Cílový uzel hrany.
 */
void addEdge(vector<vector<int>>& graph, int source, int destination);

/**
 * @brief Hlavní algoritmus pro ověření DAG a vygenerování kompletního DAGu.
 * * Funkce využívá Kahnův algoritmus (topologické třídění) ke zjištění, zda
 * zadaný graf neobsahuje cykly. Pokud je graf čistý DAG, funkce vygeneruje
 * chybějící hrany tak, aby vznikl kompletní DAG, a zapíše je do souboru.
 * * @param graph Odkaz na graf reprezentovaný jako seznam sousednosti.
 * @param v Celkový počet vrcholů v grafu.
 */
void mainAlgorithm(vector<vector<int>>& graph, int v, vector<int>& IdxToId);