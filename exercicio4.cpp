// Nome do arquivo: exercicio4.cpp
// Para compilar e executar (no Linux/macOS):
// g++ -O2 -fopenmp exercicio4.cpp -o exercicio4
// ./exercicio4

#include <iostream>
#include <vector>
#include <omp.h>

int main() {
    // Configuração inicial idêntica ao exercício anterior.
    const int TAMANHO = 1000000;
    std::vector<double> a(TAMANHO);
    std::vector<double> x(TAMANHO, 1.5);
    std::vector<double> y(TAMANHO, 2.5);
    std::vector<double> z(TAMANHO, 3.5);

    double tempo_total_inicio, tempo_total_fim;
    int num_threads_usadas = 0;

    // a) Medir o tempo total de execução.
    tempo_total_inicio = omp_get_wtime();

    // Para medir o tempo por thread, precisamos de um array para armazenar
    // os tempos individuais. O tamanho máximo é omp_get_max_threads().
    std::vector<double> tempos_threads(omp_get_max_threads());

    // Inicia a região paralela. Diferente do '#pragma omp parallel for',
    // aqui separamos a criação da região ('parallel') da distribuição do trabalho ('for').
    // Isso nos permite executar código em cada thread antes e depois do loop.
    #pragma omp parallel
    {
        // --- Código executado por CADA thread ---

        // Pega o ID da thread atual.
        int thread_id = omp_get_thread_num();
        
        // Pega o número total de threads na equipe.
        // Apenas a thread 0 precisa fazer isso para armazenar na variável global.
        // O '#pragma omp single' garante que o bloco de código {} seja executado
        // por apenas UMA thread (a primeira que chegar).
        #pragma omp single
        {
            num_threads_usadas = omp_get_num_threads();
        }

        // Cada thread marca seu próprio tempo de início.
        double tempo_thread_inicio = omp_get_wtime();

        // A diretiva '#pragma omp for' agora apenas distribui as iterações
        // do loop entre as threads que JÁ EXISTEM na região paralela.
        // A cláusula 'schedule(static)' continua definindo como essa
        // distribuição é feita.
        #pragma omp for schedule(static)
        for (int i = 0; i < TAMANHO; ++i) {
            a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
        }

        // Cada thread marca seu próprio tempo de fim.
        // A medição ocorre após o loop, mas antes da barreira implícita
        // no final da região paralela. Isso mede o tempo que a thread
        // levou para completar suas iterações.
        double tempo_thread_fim = omp_get_wtime();

        // Armazena a duração do trabalho da thread no array compartilhado.
        // O acesso 'tempos_threads[thread_id]' é seguro, pois cada thread
        // escreve em uma posição diferente do array.
        tempos_threads[thread_id] = tempo_thread_fim - tempo_thread_inicio;

    } // Fim da região paralela. Barreira de sincronização implícita aqui.

    tempo_total_fim = omp_get_wtime();

    // --- Exibição dos Resultados ---
    std::cout << "--- Resultados da Execução Paralela ---" << std::endl;

    // a) Exibe o tempo total de execução (wall time).
    std::cout << "Tempo total de execução: " << (tempo_total_fim - tempo_total_inicio) << " segundos." << std::endl;

    // c) Mostra quantas threads foram utilizadas.
    std::cout << "Número de threads utilizadas: " << num_threads_usadas << std::endl;

    // b) Exibe o tempo gasto por cada thread individualmente.
    std::cout << "\n--- Tempo por Thread ---" << std::endl;
    for (int i = 0; i < num_threads_usadas; ++i) {
        std::cout << "Thread " << i << " levou: " << tempos_threads[i] << " segundos." << std::endl;
    }

    return 0;
}