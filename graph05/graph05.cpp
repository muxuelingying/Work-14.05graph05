#include <iostream>
#include <vector>
#include <fstream>
#include <stack>
#include <list>
using namespace std;

vector<list<int>> L;   // 邻接表
void addEdge(int a, int b) {
	L[a].push_back(b);
	L[b].push_back(a);
}
void Hierholzer(int start) {
	stack<int> st;
	st.push(start);
	vector<int> path;
	while (!st.empty()) {
		int u = st.top();
		if (!L[u].empty()) {
			int v = L[u].back();
			L[u].pop_back();// 删除反向边
			for(auto it =L[v].begin();it!=L[v].end();it++){
				if (*it == u) {
					L[v].erase(it);
					break;
				}
			}
			st.push(v);
		}
		else {
			path.push_back(u);
			st.pop();
		}
	}
	if (path.empty()) {  
		cout << "图为空，无路径" << endl;
		return;
	}
	for (int i = path.size() - 1; i >= 0; i--) {
		cout << path[i];
		if (i > 0) cout << " -> ";
	}
	cout << endl;
	if (path[path.size() - 1] == path[0]) {
		cout << "起点和终点是同一个点" << endl;
	}
	else {
		cout << "起点和终点不是同一个点" << endl;
	}

	cout << endl;
}

void AdjacencyMatrix(const string& filename, vector<vector<int>>& matrix) {
	int n;
	ifstream fin(filename);
	fin >> n;
	matrix.assign(n, vector<int>(n, 0));
	int i, j;
	while (fin >> i >> j) {
		i--; j--;
		if (i < n && j < n) {
			matrix[i][j] = 1;
			matrix[j][i] = 1;
		}
	}
	fin.close();
}
void HierholzerMatrix(vector<vector<int>>& matrix, int start) {
	vector<int>point;
	int n = matrix.size();
	point.assign(n, 0);
	stack<int>st;
	st.push(start);
	vector<int>path;
	while (!st.empty()) {
		int u = st.top();
		while (point[u] < n && matrix[u][point[u]] == 0) {
			point[u]++;
		}
		if (point[u] < n) {
			matrix[u][point[u]] = 0;
			matrix[point[u]][u] = 0;
			point[u]++;
			st.push(point[u] - 1);
		}
		else {
			path.push_back(u);
			st.pop();
		}
	}
	if (path.empty()) {   // 添加这个判断
		cout << "图为空，无路径" << endl;
		return;
	}
	for (int i = path.size() - 1; i >= 0; i--) {
		cout << path[i];
		if (i > 0) cout << " -> ";
	}
	cout << endl;
	if (path[path.size() - 1] == path[0]) {
		cout << "起点和终点是同一个点" << endl;
	}
	else {
		cout << "起点和终点不是同一个点" << endl;
	}

	cout << endl;

}
int main() {
	int n; int a, b;
	int begin = 0;
	cout << "邻接表" << endl;
	ifstream fin("input.txt");
	fin >> n;
	L.resize(n);
	while (fin >> a >> b) {
		a--; b--;
		if (a >= 0 && a < n && b >= 0 && b < n)
		addEdge(a, b);
	}
	fin.close();
	int e = 0;
	for (int i = 0; i < n; i++) {
		if (L[i].size() % 2 == 1)
			e++;
	}
	if (e == 0 || e == 2) {
		cout << "存在欧拉路径" << endl;
	}
	else {
		cout << "不存在欧拉路径" << endl;
		return 0;
	}
	if (e == 2) {
		for (int i = 0; i < n; i++)
			if (L[i].size() % 2 == 1) { begin = i; break; }
	}
	else {
		for (int i = 0; i < n; i++)
			if (!L[i].empty()) { begin = i; break; }
	}
	Hierholzer(begin);

	//邻接矩阵
	cout << "邻接矩阵" << endl;
	vector<vector<int>> matrix;
	AdjacencyMatrix("input.txt", matrix);
	int temp = 0;
	for (int i = 0; i < n; i++) {
		int t = 0;
		for (int j = 0; j < n; j++) {
			if (matrix[i][j] == 1)
				t++;
		}
		if (t % 2 == 1)temp++;
	}
	if (temp == 0 || temp == 2) {
		cout << "存在欧拉路径" << endl;
	}
	else {
		cout << "不存在欧拉路径" << endl;
		return 0;
	}
	int start = 0;
	if (temp == 2) {
		for (int i = 0; i < n; i++) {
			int deg = 0;
			for (int j = 0; j < n; j++) if (matrix[i][j]) deg++;
			if (deg % 2 == 1) { 
				start = i; break;
			}
		}
	}
	else {
		for (int i = 0; i < n; i++) {
			int deg = 0;
			for (int j = 0; j < n; j++) if (matrix[i][j]) deg++;
			if (deg > 0) {
				start = i; break;
			}
		}
	}
	HierholzerMatrix(matrix, start);
}
