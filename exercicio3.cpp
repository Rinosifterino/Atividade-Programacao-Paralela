// Nome do arquivo: exercicio3.cpp
// Para compilar e executar (no Linux/macOS):
// g++ -O2 -fopenmp exercicio3.cpp -o exercicio3  // -O2 para otimização
// ./exercicio3

#include <iostream>
#include <vector>
#include <cmath> // Para a função pow()
#include <omp.h> // Para medir o tempo com omp_get_wtime()

int main() {
    // --- Comentários da Configuração Inicial ---
    // Define o tamanho dos vetores como 1.000.000.
    const int TAMANHO = 1000000;

    // Aloca os vetores dinamicamente. Usamos std::vector por segurança e conveniência.
    // Usamos 'double' para maior precisão em cálculos com ponto flutuante.
    std::vector<double> a(TAMANHO);
    std::vector<double> x(TAMANHO);
    std::vector<double> y(TAMANHO);
    std::vector<double> z(TAMANHO);

    // Inicializa os vetores de entrada com valores de exemplo.
    // Em um cenário real, esses dados viriam de algum arquivo ou cálculo anterior.
    for (int i = 0; i < TAMANHO; ++i) {
        x[i] = i * 0.5;
        y[i] = i * 1.5;
        z[i] = i * 2.5;
    }

    // Variáveis para armazenar o tempo de início e fim.
    double tempo_inicio, tempo_fim;

    // --- a) Versão Sequencial ---
    std::cout << "--- Iniciando Versão Sequencial ---" << std::endl;

    // Função OpenMP: omp_get_wtime()
    // Retorna o tempo em segundos (com precisão de duplo ponto flutuante)
    // decorrido desde um ponto fixo no passado. É ideal para medir intervalos.
    tempo_inicio = omp_get_wtime();

    // Loop sequencial padrão para calcular a expressão.
    // Cada iteração é independente das outras, o que torna este loop
    // um candidato perfeito para paralelização.
    for (int i = 0; i < TAMANHO; ++i) {
        // Cálculo da expressão: a[i] = x[i]^2 + y[i]^2 + z[i]^2
        // Usar multiplicação (x[i] * x[i]) costuma ser mais rápido que pow(x[i], 2).
        a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
    }

    tempo_fim = omp_get_wtime();
    // c) Mostra o tempo total de execução da versão sequencial.
    std::cout << "Tempo de execução sequencial: " << (tempo_fim - tempo_inicio) << " segundos." << std::endl;

    // --- b) Versão Paralela ---
    std::cout << "\n--- Iniciando Versão Paralela ---" << std::endl;

    tempo_inicio = omp_get_wtime();

    // Diretiva OpenMP para paralelizar o loop 'for'.
    // '#pragma omp parallel for': Divide as iterações do loop entre as threads.
    //
    // Cláusula 'schedule(static)':
    // Define a estratégia de escalonamento (distribuição das iterações).
    // 'static': As iterações são divididas em blocos (chunks) de tamanho aproximadamente
    // igual e distribuídas para as threads de forma fixa ANTES do loop começar.
    // Por exemplo, com 1.000.000 de iterações e 4 threads, a Thread 0 fica com 0-249999,
    // a Thread 1 com 250000-499999, e assim por diante.
    // É muito eficiente (baixo overhead) quando cada iteração leva o mesmo tempo,
    // que é o caso deste exercício.
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < TAMANHO; ++i) {
        a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
    }

    tempo_fim = omp_get_wtime();
    // c) Mostra o tempo total de execução da versão paralela.
    std::cout << "Tempo de execução paralelo: " << (tempo_fim - tempo_inicio) << " segundos." << std::endl;

    return 0;
}