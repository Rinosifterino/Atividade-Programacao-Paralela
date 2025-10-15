// Nome do arquivo: exercicio2.cpp
// Para compilar e executar (no Linux/macOS):
// g++ -fopenmp exercicio2.cpp -o exercicio2
// ./exercicio2

#include <iostream>
#include <vector>
#include <omp.h>

int main() {
    // --- Comentários da Configuração Inicial ---

    // Define o tamanho do vetor. Usar uma constante torna o código mais legível
    // e fácil de modificar.
    const int TAMANHO_VETOR = 100;

    // a) Cria um vetor 'v' de inteiros.
    // std::vector é um container da biblioteca padrão do C++ que gerencia o armazenamento
    // de forma automática.
    // O construtor (TAMANHO_VETOR, 1) cria um vetor com 100 posições,
    // e inicializa todas elas com o valor 1.
    std::vector<int> v(TAMANHO_VETOR, 1);

    // --- b) Versão Sequencial ---
    long long soma_sequencial = 0; // Usamos long long para evitar overflow com vetores maiores.

    // Este é um loop 'for' padrão do C++. Ele itera de 0 a 99.
    // Em cada iteração, o elemento v[i] é somado à variável 'soma_sequencial'.
    // Como este loop é executado por apenas uma thread (a thread principal),
    // não há risco de concorrência.
    for (int i = 0; i < TAMANHO_VETOR; ++i) {
        soma_sequencial += v[i];
    }

    std::cout << "Resultado da Soma Sequencial: " << soma_sequencial << std::endl;

    // --- c) Versão Paralela com Reduction ---
    long long soma_paralela = 0;

    // Diretiva OpenMP para paralelizar um loop 'for'.
    // '#pragma omp parallel for' instrui o OpenMP a dividir as iterações do loop
    // entre as threads disponíveis. Por exemplo, com 4 threads e 100 iterações,
    // cada thread poderia processar 25 iterações.
    //
    // Cláusula 'reduction(+:soma_paralela)':
    // Esta é a parte crucial. Ela resolve o problema de "condição de corrida".
    // Funcionamento:
    // 1. O OpenMP cria uma cópia privada da variável 'soma_paralela' para cada thread,
    //    inicializada com o valor neutro da operação (0 para soma).
    // 2. Cada thread executa sua parte do loop e acumula o resultado em sua cópia privada.
    //    Como cada thread modifica apenas sua própria cópia, não há conflito.
    // 3. Ao final do loop, o OpenMP automaticamente combina (reduz) os valores de todas as
    //    cópias privadas em uma única variável global 'soma_paralela' usando o operador
    //    especificado (+).
    #pragma omp parallel for reduction(+:soma_paralela)
    for (int i = 0; i < TAMANHO_VETOR; ++i) {
        soma_paralela += v[i];
    }

    std::cout << "Resultado da Soma Paralela (com reduction): " << soma_paralela << std::endl;

    return 0;
}