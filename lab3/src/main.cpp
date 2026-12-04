#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <string>
#include <iomanip>
#include <random>
#include <mpi.h>

using namespace std;
using namespace std::chrono;

void readMatrix(const string& filename, int& N, vector<double>& matrix) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл " << filename << endl;
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    file >> N;
    matrix.resize(N * N);
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            file >> matrix[i * N + j];
    file.close();
}

void writeMatrix(const string& filename, int N, const vector<double>& matrix) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось создать файл " << filename << endl;
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    file << N << "\n";
    file << fixed << setprecision(4);
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j)
            file << matrix[i * N + j] << " ";
        file << "\n";
    }
    file.close();
}

void generateRandomMatrix(const string& filename, int N) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось создать файл " << filename << endl;
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    file << N << "\n";
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(1.0, 10.0);

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            file << dis(gen) << " ";
        }
        file << "\n";
    }
    file.close();
}

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (argc == 5 && string(argv[1]) == "--gen") {
        if (rank == 0) {
            int N = stoi(argv[2]);
            generateRandomMatrix(argv[3], N);
            generateRandomMatrix(argv[4], N);
            cout << "Сгенерированы матрицы " << N << "x" << N << endl;
        }
        MPI_Finalize();
        return 0;
    }

    if (argc < 4) {
        if (rank == 0) {
            cerr << "Использование:" << endl;
            cerr << "  mpiexec -n <N> " << argv[0] << " <file_A> <file_B> <file_result>" << endl;
            cerr << "  mpiexec -n 1 " << argv[0] << " --gen <N> <file_A> <file_B>" << endl;
        }
        MPI_Finalize();
        return 1;
    }

    string fileA = argv[1];
    string fileB = argv[2];
    string fileRes = argv[3];

    int N = 0;
    vector<double> A, B, C;

    MPI_Barrier(MPI_COMM_WORLD);
    double start_time = MPI_Wtime();

    if (rank == 0) {
        cout << "Чтение матриц..." << endl;
        int N_B = 0;
        readMatrix(fileA, N, A);
        readMatrix(fileB, N_B, B);

        if (N != N_B) {
            cerr << "Ошибка: Размеры матриц не совпадают!" << endl;
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        C.resize(N * N, 0.0);
        cout << "Размер задачи (N): " << N << endl;
    }

    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank != 0) {
        B.resize(N * N);
        A.resize(N * N);
    }

    MPI_Bcast(B.data(), N * N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    int rows_per_proc = N / size;
    int remaining_rows = N % size;
    int local_rows = rows_per_proc + (rank < remaining_rows ? 1 : 0);

    vector<int> sendcounts(size), displs(size);
    for (int i = 0; i < size; ++i) {
        int r = rows_per_proc + (i < remaining_rows ? 1 : 0);
        sendcounts[i] = r * N;
        displs[i] = (i * rows_per_proc + min(i, remaining_rows)) * N;
    }

    vector<double> local_A(local_rows * N);
    vector<double> local_C(local_rows * N, 0.0);

    MPI_Scatterv(rank == 0 ? A.data() : NULL, sendcounts.data(), displs.data(), MPI_DOUBLE,
        local_A.data(), local_rows * N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    for (int i = 0; i < local_rows; ++i) {
        for (int j = 0; j < N; ++j) {
            double sum = 0.0;
            for (int k = 0; k < N; ++k) {
                sum += local_A[i * N + k] * B[k * N + j];
            }
            local_C[i * N + j] = sum;
        }
    }

    MPI_Gatherv(local_C.data(), local_rows * N, MPI_DOUBLE,
        rank == 0 ? C.data() : NULL, sendcounts.data(), displs.data(), MPI_DOUBLE, 0, MPI_COMM_WORLD);

    double end_time = MPI_Wtime();

    if (rank == 0) {
        cout << "Время выполнения: " << fixed << setprecision(4) << (end_time - start_time) << " сек." << endl;
        writeMatrix(fileRes, N, C);
        cout << "Результат сохранен в " << fileRes << endl;
    }

    MPI_Finalize();
    return 0;
}