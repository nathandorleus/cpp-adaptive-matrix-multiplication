#include <bits/stdc++.h>
#include <pthread.h>
#include <chrono>
using namespace std;
using namespace std::chrono;

// matrices based on the user's input
vector<vector<int>> matrixA;
vector<vector<int>> matrixB;
vector<vector<int>> matrixC;

int n; // the size of the matrix
int numThreads;

// matrix size threshold
const int THRESHOLD = 100;

// thread function
void *multi(void* arg){
	int thread_id = *(int*)arg;

    	// each thread processes different rows
    	for(int i = thread_id; i < n; i += numThreads){
        	for(int j = 0; j < n; j++){
            		for(int k = 0; k < n; k++){
                		matrixC[i][j] += matrixA[i][k] * matrixB[k][j];
            		}
        	}
    	}

    	return NULL;
}

// function for serial computing
void serialMultiply(){
    	for(int i = 0; i < n; i++){
        	for(int j = 0; j < n; j++){
            		for(int k = 0; k < n; k++){
                		matrixC[i][j] += matrixA[i][k] * matrixB[k][j];
            		}
        	}
    	}
}

int main(){
    	// asks the user to enter the size of the matrix
    	cout << "enter the size of the matrix: ";
    	cin >> n;

    	// checks for an invalid input
    	if(n <= 0){
        	cout << "invalid matrix size" << endl;
        	return 1;
    	}

    	// automatically selects a computing method (serial or parallel)
    	bool useParallel = (n >= THRESHOLD);

    	if(useParallel){
        	cout << endl << "Parallel Computing Selected." << endl;

        	// asks for threads only when using parallel computing
        	cout << endl << "enter the number of threads: ";
        	cin >> numThreads;

        	if(numThreads <= 0){
            		cout << "invalid number of threads" << endl;
            		return 1;
        	}

    	}
	
	else{
        	cout << endl << "Serial Computing Selected." << endl << endl;
        	cout << "Threads will not be used." << endl;
    	}

    	// creates the matrices
    	matrixA.resize(n, vector<int>(n, 0));
    	matrixB.resize(n, vector<int>(n, 0));
    	matrixC.resize(n, vector<int>(n, 0));

    	// generate random values in matrix A and matrix B
    	for(int i = 0; i < n; i++){
        	for(int j = 0; j < n; j++){
            		matrixA[i][j] = rand() % 10;
           		matrixB[i][j] = rand() % 10;
        	}
    	}

    	// displays Matrix A
    	cout << endl << "Matrix A" << endl;

    	for(int i = 0; i < n; i++){
        	for(int j = 0; j < n; j++)
            		cout << matrixA[i][j] << " ";
        	cout << endl;
    	}

    	// displays Matrix B
    	cout << endl << "Matrix B" << endl;

    	for(int i = 0; i < n; i++){
        	for(int j = 0; j < n; j++)
            		cout << matrixB[i][j] << " ";
        	cout << endl;
    	}

    	auto start = high_resolution_clock::now();

    	if(useParallel){
        	// create threads
        	vector<pthread_t> threads(numThreads);
        	vector<int> thread_ids(numThreads);

        	int created = 0;

        	for(int i = 0; i < numThreads; i++){
			thread_ids[i] = i;

            		int result = pthread_create(&threads[i], NULL, multi, &thread_ids[i]);

            		if(result != 0){
                		cout << "error creating thread " << i << endl;
                		break;
            		}

            		created++;
        	}

        	// waiting for all threads to complete
        	for(int i = 0; i < created; i++){
            		pthread_join(threads[i], NULL);
        	}

    	}

	else{
		// perform serial multiplication
        	serialMultiply();
    	}

    	auto stop = high_resolution_clock::now();

    	auto durationUS = duration_cast<microseconds>(stop - start);
    	auto durationMS = duration_cast<milliseconds>(stop - start);
    	auto durationS = duration_cast<seconds>(stop - start);

    	// displays the product
    	cout << endl << "Multiplication of A and B" << endl;

    	for(int i = 0; i < n; i++){
        	for(int j = 0; j < n; j++)
            		cout << matrixC[i][j] << " ";
        	cout << endl;
    	}

    	// display computing methods
    	if(useParallel){
	    	cout << endl << "Computing Method: Parallel" << endl << endl;
    	}

    	else{
	    	cout << endl << "Computing Method: Serial" << endl << endl;
    	}

    	cout << "Execution Time: " << durationUS.count() << " microseconds" << endl << endl;
    	cout << "Execution Time: " << durationMS.count() << " milliseconds" << endl << endl;
    	cout << "Execution Time: " << durationS.count() << " seconds" << endl << endl;

    	return 0;
}
