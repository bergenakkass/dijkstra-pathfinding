#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX 100

int graph[MAX][MAX];
int n;

// 1. Grafı dosyadan oku (ESKİ HALİNE GERİ GETİRDİK)
void loadGraph(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Dosya acilamadi!\n");
        exit(1);
    }

    fscanf(fp, "%d", &n);

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            fscanf(fp, "%d", &graph[i][j]);

    fclose(fp);
}

// 2. Grafı ekrana yazdır
void printGraph() {
    printf("\n--- GRAPH ---\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4d ", graph[i][j]);
        }
        printf("\n");
    }
}

// 3. En küçük mesafeyi bul
int minDistance(int dist[], int visited[]) {
    int min = INT_MAX, index = -1;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && dist[i] < min) {
            min = dist[i];
            index = i;
        }
    }
    return index;
}

// 4. Yolu yazdır
void printPath(int parent[], int j) {
    if (parent[j] == -1)
        return;

    printPath(parent, parent[j]);
    printf("%d -> ", j);
}

// 5. Dijkstra
void dijkstra(int start, int end) {
    int dist[MAX];
    int visited[MAX] = {0};
    int parent[MAX];

    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }

    dist[start] = 0;

    for (int count = 0; count < n - 1; count++) {
        int u = minDistance(dist, visited);
        if (u == -1) break;

        visited[u] = 1;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[u][v] &&
                dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    if (dist[end] == INT_MAX) {
        printf("\nYol bulunamadi.\n");
        return;
    }

    printf("\nEn kisa mesafe: %d\n", dist[end]);
    printf("Yol: %d -> ", start);
    printPath(parent, end);
    printf("END\n");
}

// 6. Menü
void menu() {
    int choice, start, end;

    while (1) {
        printf("\n==== MENU ====\n");
        printf("1. Grafi Goster\n");
        printf("2. En Kisa Yol Bul\n");
        printf("3. Cikis\n");
        printf("Secim: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printGraph();
                break;
            case 2:
                printf("Baslangic node: ");
                scanf("%d", &start);
                printf("Hedef node: ");
                scanf("%d", &end);

                if (start < 0 || start >= n || end < 0 || end >= n) {
                    printf("Gecersiz node!\n");
                } else {
                    dijkstra(start, end);
                }
                break;
            case 3:
                printf("Cikis yapiliyor...\n");
                return;
            default:
                printf("Hatali secim!\n");
        }
    }
}

// 7. MAIN EN ALTTA OLMALI
int main() {
    // Sadece "graph.txt" yazmamız yeterli çünkü artık terminalde doğru klasördesin
    loadGraph("graph.txt"); 
    menu();
    return 0;
}