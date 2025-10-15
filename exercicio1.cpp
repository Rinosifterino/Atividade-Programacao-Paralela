// Nome do arquivo: exercicio1.cpp
// Para compilar e executar (no Linux/macOS):
// g++ -fopenmp exercicio1.cpp -o exercicio1
// ./exercicio1

// --- Comentários Gerais ---
// A biblioteca <iostream> é incluída para permitir operações de entrada e saída,
// como imprimir no console (usando std::cout).
#include <iostream>
// A biblioteca <omp.h> é essencial para utilizar as funcionalidades do OpenMP,
// como as diretivas de paralelismo e as funções de runtime.
#include <omp.h>

int main() {
    // --- Comentários da Função Principal ---

    // Define o número de threads que serão criadas na próxima região paralela.
    // Esta função, omp_set_num_threads(), é uma forma programática de configurar
    // o número de threads, atendendo ao requisito 'c' do exercício.
    omp_set_num_threads(4);

    // Início da região paralela.
    // A diretiva '#pragma omp parallel' instrui o compilador a criar um time de threads.
    // O código dentro do bloco {} a seguir será executado por cada uma das threads criadas.
    // Todas as threads executam o mesmo código de forma independente.
    #pragma omp parallel
    {
        // --- Comentários da Região Paralela ---

        // Declaração de uma variável para armazenar o ID da thread.
        // Como esta variável é declarada DENTRO da região paralela, cada thread
        // terá sua própria cópia privada da variável 'thread_id'.
        int thread_id;

        // Declaração de uma variável para armazenar o número total de threads.
        // Assim como 'thread_id', 'total_threads' é uma variável privada para cada thread.
        int total_threads;

        // Função do OpenMP: omp_get_thread_num()
        // Retorna o identificador (ID) da thread que está executando esta linha de código.
        // O ID é um inteiro que vai de 0 até (número total de threads - 1).
        // A thread principal (master) sempre tem o ID 0.
        thread_id = omp_get_thread_num();

        // Função do OpenMP: omp_get_num_threads()
        // Retorna o número total de threads que estão atualmente na equipe,
        // ou seja, dentro da região paralela.
        total_threads = omp_get_num_threads();

        // Imprime a mensagem formatada no console.
        // Cada thread executará esta linha, resultando em 4 mensagens impressas
        // (uma para cada thread), já que configuramos para usar 4 threads.
        // A ordem de impressão não é garantida, pois o escalonador do sistema
        // operacional decide qual thread executa em que momento.
        std::cout << "Olá! Eu sou a thread " << thread_id
                  << " de um total de " << total_threads << " threads." << std::endl;

    } // Fim da região paralela. As threads são sincronizadas aqui e depois destruídas.

    return 0;
}