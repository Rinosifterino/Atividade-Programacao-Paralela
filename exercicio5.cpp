// Nome do arquivo: exercicio5.cpp
// Para compilar e executar (no Linux/macOS):
// g++ -O2 -fopenmp exercicio5.cpp -o exercicio5
// ./exercicio5

#include <iostream>
#include <vector>
#include <omp.h>
#include <iomanip> // Para std::fixed e std::setprecision

// --- Função de Cálculo ---
// Criamos uma função para encapsular a lógica e evitar repetição de código.
// Parâmetros:
// - a, x, y, z: Referências para os vetores.
// - num_threads: Quantidade de threads a serem usadas.
// - schedule_type: String que define o tipo de escalonamento ("static" ou "dynamic").
void run_test(std::vector<double>& a, const std::vector<double>& x,
              const std::vector<double>& y, const std::vector<double>& z,
              int num_threads, const std::string& schedule_type) {

    // Configura o número de threads para esta execução.
    omp_set_num_threads(num_threads);

    double start_time, end_time;
    const int TAMANHO = a.size();
    
    // Imprime o cabeçalho do teste.
    std::cout << "Executando com " << num_threads << " threads e schedule(" << schedule_type << ")..." << std::endl;

    start_time = omp_get_wtime();

    if (schedule_type == "static") {
        // Diretiva com schedule(static).
        // A divisão do trabalho é pré-calculada e fixa.
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < TAMANHO; ++i) {
            a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
        }
    } else if (schedule_type == "dynamic") {
        // Diretiva com schedule(dynamic, 1000).
        // 'dynamic': As iterações são distribuídas sob demanda.
        // Parâmetro '1000': Este é o tamanho do chunk (bloco). As iterações são
        // agrupadas em blocos de 1000. Quando uma thread fica ociosa, ela
        // solicita o próximo bloco de 1000 iterações disponível para processar.
        #pragma omp parallel for schedule(dynamic, 1000)
        for (int i = 0; i < TAMANHO; ++i) {
            a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
        }
    }
    
    end_time = omp_get_wtime();

    // Imprime o tempo de execução formatado.
    std::cout << "  -> Tempo de execução: " << std::fixed << std::setprecision(6) << (end_time - start_time) << " segundos." << std::endl;
}

int main() {
    // Configuração inicial.
    const int TAMANHO = 1000000;
    std::vector<double> a(TAMANHO);
    std::vector<double> x(TAMANHO, 1.5);
    std::vector<double> y(TAMANHO, 2.5);
    std::vector<double> z(TAMANHO, 3.5);

    // b) Vetor com as quantidades de threads a serem testadas.
    std::vector<int> thread_counts = {2, 4, 8};

    for (int count : thread_counts) {
        std::cout << "\n--- TESTANDO COM " << count << " THREADS ---" << std::endl;
        // a) Executa para schedule(static) e schedule(dynamic).
        run_test(a, x, y, z, count, "static");
        run_test(a, x, y, z, count, "dynamic");
    }

    return 0;
}