#include <stdio.h>

#define MAX 100

int comparacoes = 0;
int trocas = 0;

void resetarContadores() {
    comparacoes = 0;
    trocas = 0;
}

void mostrarVetor(int v[], int n) {
    printf("Estrutura atual: ");
    for(int i = 0; i < n; i++)
        printf("%d ", v[i]);
    printf("\n");
}

/* ---------------- BUBBLE ---------------- */

void bubbleSort(int v[], int n) {
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            comparacoes++;
            if(v[j] > v[j+1]) {
                int temp = v[j];
                v[j] = v[j+1];
                v[j+1] = temp;
                trocas++;
            }
        }
    }
}

/* ---------------- SELECTION ---------------- */

void selectionSort(int v[], int n) {
    for(int i = 0; i < n-1; i++) {
        int min = i;

        for(int j = i+1; j < n; j++) {
            comparacoes++;
            if(v[j] < v[min])
                min = j;
        }

        if(min != i) {
            int temp = v[i];
            v[i] = v[min];
            v[min] = temp;
            trocas++;
        }
    }
}

/* ---------------- INSERTION ---------------- */

void insertionSort(int v[], int n) {
    for(int i = 1; i < n; i++) {
        int chave = v[i];
        int j = i-1;

        while(j >= 0 && v[j] > chave) {
            comparacoes++;
            v[j+1] = v[j];
            j--;
            trocas++;
        }
        v[j+1] = chave;
    }
}

/* ---------------- QUICK ---------------- */

int particiona(int v[], int inicio, int fim) {
    int pivo = v[fim];
    int i = inicio - 1;

    for(int j = inicio; j < fim; j++) {
        comparacoes++;
        if(v[j] < pivo) {
            i++;

            int temp = v[i];
            v[i] = v[j];
            v[j] = temp;
            trocas++;
        }
    }

    int temp = v[i+1];
    v[i+1] = v[fim];
    v[fim] = temp;
    trocas++;

    return i+1;
}

void quickSort(int v[], int inicio, int fim) {
    if(inicio < fim) {
        int p = particiona(v, inicio, fim);

        quickSort(v, inicio, p-1);
        quickSort(v, p+1, fim);
    }
}

/* ---------------- MERGE ---------------- */

void merge(int v[], int inicio, int meio, int fim) {
    int i = inicio, j = meio+1, k = 0;
    int temp[MAX];

    while(i <= meio && j <= fim) {
        comparacoes++;
        if(v[i] < v[j])
            temp[k++] = v[i++];
        else
            temp[k++] = v[j++];
    }

    while(i <= meio)
        temp[k++] = v[i++];

    while(j <= fim)
        temp[k++] = v[j++];

    for(i = inicio, k = 0; i <= fim; i++, k++)
        v[i] = temp[k];
}

void mergeSort(int v[], int inicio, int fim) {
    if(inicio < fim) {
        int meio = (inicio + fim) / 2;

        mergeSort(v, inicio, meio);
        mergeSort(v, meio+1, fim);
        merge(v, inicio, meio, fim);
    }
}

/* ---------------- SHELL ---------------- */

void shellSort(int v[], int n) {
    for(int gap = n/2; gap > 0; gap /= 2) {
        for(int i = gap; i < n; i++) {

            int temp = v[i];
            int j;

            for(j = i; j >= gap && v[j-gap] > temp; j -= gap) {
                comparacoes++;
                v[j] = v[j-gap];
                trocas++;
            }

            v[j] = temp;
        }
    }
}

/* ---------------- HEAP ---------------- */

void heapify(int v[], int n, int i) {
    int maior = i;
    int esq = 2*i + 1;
    int dir = 2*i + 2;

    if(esq < n && v[esq] > v[maior])
        maior = esq;

    if(dir < n && v[dir] > v[maior])
        maior = dir;

    if(maior != i) {
        int temp = v[i];
        v[i] = v[maior];
        v[maior] = temp;
        trocas++;

        heapify(v, n, maior);
    }
}

void heapSort(int v[], int n) {

    for(int i = n/2 -1; i >=0; i--)
        heapify(v, n, i);

    for(int i = n-1; i >0; i--) {
        int temp = v[0];
        v[0] = v[i];
        v[i] = temp;
        trocas++;

        heapify(v, i, 0);
    }
}

/* ---------------- MAIN ---------------- */

int main() {

    int vetor[MAX];
    int n = 0;
    int escolha;
    int total;

    printf("Escolha o algoritmo:\n");
    printf("1 - Bubble Sort\n");
    printf("2 - Selection Sort\n");
    printf("3 - Insertion Sort\n");
    printf("4 - Quick Sort\n");
    printf("5 - Merge Sort\n");
    printf("6 - Shell Sort\n");
    printf("7 - Heap Sort\n");

    printf("Opcao: ");
    scanf("%d", &escolha);

    printf("Quantos valores deseja inserir? ");
    scanf("%d", &total);

    for(int i = 0; i < total; i++) {

        printf("Digite o valor: ");
        scanf("%d", &vetor[n]);

        n++;

        resetarContadores();

        switch(escolha) {
            case 1: bubbleSort(vetor,n); break;
            case 2: selectionSort(vetor,n); break;
            case 3: insertionSort(vetor,n); break;
            case 4: quickSort(vetor,0,n-1); break;
            case 5: mergeSort(vetor,0,n-1); break;
            case 6: shellSort(vetor,n); break;
            case 7: heapSort(vetor,n); break;
        }

        mostrarVetor(vetor,n);

        printf("Comparacoes: %d\n", comparacoes);
        printf("Trocas: %d\n\n", trocas);
    }

    return 0;
}
