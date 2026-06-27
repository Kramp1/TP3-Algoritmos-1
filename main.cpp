#include <vector>
#include <stack>
#include <stdio.h>

int min(int a, int b) {
	if (a < b)
		return a;
	return b;
}

int max(int a, int b) {
	if (a > b)
		return a;
	return b;
}

struct Aresta {
	int v;       //destino 
	long long w; //peso
};

class Vertex
{
public:
	Vertex();
	void insertNeighbour(Aresta* v); //insere aresta na lista de adjacencia do vertice
	std::vector<Aresta*> adj;
};

Vertex::Vertex()
{
}

void Vertex::insertNeighbour(Aresta* v)
{
	this->adj.push_back(v);
}

int main() {
	int N, M;
	long long T;

	scanf_s("%d", &N);
	scanf_s("%d", &M);
	scanf_s("%lld", &T);

	std::vector<Vertex> vertices(N);

	for (int i = 0; i < M; i++) {
		int u, v;
		long long w;
		scanf_s("%d %d %lld", &u, &v, &w);

		Aresta* a = new Aresta{ v - 1, w };

		vertices[u - 1].insertNeighbour(a);
	}

	std::vector<std::vector<long long>> DP(N, std::vector<long long>(N)); //matriz para DP
	std::vector<std::vector<long long>> PI(N, std::vector<long long>(N)); //matriz de pais

	for (int i = 0; i < N; i++) { //inicializa as posições da matriz com infinito
		for (int j = 0; j < N; j++) {
			DP[i][j] = 1e18;
			PI[i][j] = 1e18;
		}
	}

	for (auto edge : vertices[0].adj) { //caso base da primeira linha
		DP[0][edge->v] = edge->w;
		PI[0][edge->v] = 0;
	}

	for (int k = 1; k < N; k++) {
		for (int j = 0; j < N; j++) {
			if (DP[k - 1][j] < 1e18) {
				for (auto edge : vertices[j].adj) {
					if (DP[k][edge->v] > DP[k - 1][j] + edge->w){
						DP[k][edge->v] = DP[k - 1][j] + edge->w;
						PI[k][edge->v] = j;
					}
				}
			}
		}
	}

	int maxIdx = -1;
	for (int i = N - 1; i >= 0; i--) {
		if (DP[i][N - 1] <= T) {
			maxIdx = i;
			break;
		}
	}

	if (maxIdx == -1) {
		printf("%d", -1);
		return 1;
	}

	printf("%lld\n", maxIdx + 2);

	std::stack<int> s;
	
	int j = N - 1;
	s.push(j);

	for (int i = maxIdx; i >= 0; i--) {
		s.push(PI[i][j]);
		j = PI[i][j];
	}

	while (!s.empty()) {
		printf("%d ", s.top() + 1);
		s.pop();
	}

	return 0;
}