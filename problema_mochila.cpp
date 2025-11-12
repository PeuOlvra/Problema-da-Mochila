#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <numeric>
#include <cstdlib>
#include <chrono>
using namespace std;

// Constantes para o problema da mochila
const int numero_itens = 5;
const int capacidade_maxima = 10;
const vector<string> nomes = {"Livro", "Laptop", "Comida", "Barraca", "Agua"};
const vector<int> pesos = {4, 3, 2, 5, 1};
const vector<int> valores = {10, 8, 5, 12, 3};

// Constantes para o algoritmo genético
const int tamanho_populacao = 10;
const int numero_geracoes = 50;
const double probabilidade_mutacao = 0.1;

class Individuo 
{
    private:
        vector<bool> genes; // 0 (fora) ou 1 (dentro) para cada item
        int fitness;        // Valor total dos itens válidos
        int peso_atual;     // Peso total dos itens

    public:
        // Gera um individuo aleatório 
        Individuo() : genes(numero_itens), fitness(0), peso_atual(0) 
        {
            for (int i = 0; i < numero_itens; ++i) 
            {
                genes[i] = (rand() % 2 == 1);
            }
            calcular_fitness();
        }
        // Cria os filhos através dos genes recebidos
        Individuo(const vector<bool>& novos_genes) : genes(novos_genes) 
        {
            calcular_fitness();
        }
        void calcular_fitness() 
        {
            peso_atual = 0;
            fitness = 0;
            for (int i = 0; i < numero_itens; ++i) 
            {
                if (genes[i]) 
                {
                    peso_atual += pesos[i];
                    fitness += valores[i];
                }
            }
            // Solução inválida
            if (peso_atual > capacidade_maxima) 
            {
                fitness = 0; 
            }
        }
        // Para ler os valores privados
        int get_fitness() const { return fitness; }
        int get_peso() const { return peso_atual; }
        const vector<bool>& get_genes() const { return genes; }
        vector<bool>& get_genes_mutaveis() { return genes; } // Permite acesso para mutação
        // Para exibir o melhor de cada geração
        void exibir_cromossomo() const 
        {
            cout << "[";
            for (bool gene : genes) 
            {
                cout << (gene ? "1" : "0");
            }
            cout << "] F: " << fitness << " | P: " << peso_atual << endl;
        }
        // Exibição
        void exibir_solucao() const 
        {
            cout << "\nItens Selecionados na Mochila:" << endl;
            bool primeiro = true;
            for (int i = 0; i < numero_itens; ++i) 
            {
                if (genes[i]) 
                {
                    if (!primeiro) 
                    {
                        cout << ", ";
                    }
                    cout << nomes[i];
                    primeiro = false;
                }
            }
            if (primeiro) 
            {
                cout << "Nenhum item válido foi selecionado.";
            }
            cout << endl;
            cout << "Peso Total: " << peso_atual << " / " << capacidade_maxima << endl;
            cout << "Fitness: " << fitness << endl;
        }
};
// Ordena pelo maior fitness
bool comparar_individuos(const Individuo& a, const Individuo& b) 
{
    return a.get_fitness() > b.get_fitness();
}

class AlgoritmoGenetico 
{
    private:
        vector<Individuo> populacao;
        Individuo melhor_solucao;
        Individuo selecionar_pai() 
        {
            // Escolhe aleatoriamente 
            int idx1 = rand() % tamanho_populacao;
            int idx2 = rand() % tamanho_populacao;
            // Retorna o melhor fitness
            if (populacao[idx1].get_fitness() > populacao[idx2].get_fitness()) 
            {
                return populacao[idx1];
            } 
            else 
            {
                return populacao[idx2];
            }
        }
        Individuo cruzamento(const Individuo& pai1, const Individuo& pai2) 
        {
            vector<bool> genes_filho(numero_itens);
            int ponto_corte = 1 + (rand() % (numero_itens - 1));        
            const auto& genes1 = pai1.get_genes();
            const auto& genes2 = pai2.get_genes();
            // Pega a primeira parte do pai1
            for (int i = 0; i < ponto_corte; ++i) 
            {
                genes_filho[i] = genes1[i];
            }
            // Pega a segunda parte do pai2
            for (int i = ponto_corte; i < numero_itens; ++i) 
            {
                genes_filho[i] = genes2[i];
            }
            return Individuo(genes_filho);
        }
        void mutacao(Individuo& individuo) 
        {
            vector<bool>& genes = individuo.get_genes_mutaveis();
            for (int i = 0; i < numero_itens; ++i) 
            {
                if ((double)rand() / RAND_MAX < probabilidade_mutacao) 
                {
                    genes[i] = !genes[i]; // Inverte o bit
                }
            }
            // Recalcula o fitness após a mutação
            individuo.calcular_fitness();
        }
    public:
        // Cria a população
        AlgoritmoGenetico() 
        {
            populacao.reserve(tamanho_populacao);
            for (int i = 0; i < tamanho_populacao; ++i) 
            {
                populacao.push_back(Individuo());
            }
            // Cria a melhor solução com o primeiro individuo
            melhor_solucao = populacao[0]; 
        }
        void rodar_evolucao() 
        {
            // Inicio do timer
            auto start_time = chrono::high_resolution_clock::now();
            cout << "---------- Início ----------" << endl;
            for (int g = 0; g < numero_geracoes; ++g) 
            {
                // Ordena a população 
                sort(populacao.begin(), populacao.end(), comparar_individuos);
                // Atualiza a melhor solução
                if (populacao[0].get_fitness() > melhor_solucao.get_fitness()) 
                {
                    melhor_solucao = populacao[0];
                }
                vector<Individuo> nova_populacao;
                // Adiciona o melhor indivíduo diretamente à próxima geração
                nova_populacao.push_back(populacao[0]);
                // Cria nova geração
                while (nova_populacao.size() < tamanho_populacao) 
                {
                    Individuo pai = selecionar_pai();
                    Individuo mae = selecionar_pai();
                    Individuo filho = cruzamento(pai, mae);
                    mutacao(filho);
                    nova_populacao.push_back(filho);
                }
                // Substitui a população
                populacao = nova_populacao;
                // Fim do timer
                auto end_time = chrono::high_resolution_clock::now();
                // Calcula a duração em milissegundos
                auto duration = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
                cout << "\n[Geração " << g + 1 << "] - "; 
                cout << "Melhor individuo: [";
                for (bool gene : populacao[0].get_genes()) 
                {
                    cout << (gene ? "1" : "0");
                }
                cout << "]";
                cout << " | Fitness: " << populacao[0].get_fitness();
                cout << " | Tempo: " << duration.count() << " µs" << endl;
            }
                cout << "\n---------- Fim ----------" << endl;
                melhor_solucao.exibir_solucao();
                cout << endl;
        }
};

int main() 
{
    // Inicia com números aleatórios
    srand(time(0));
    AlgoritmoGenetico A;
    A.rodar_evolucao();
    return 0;
}
