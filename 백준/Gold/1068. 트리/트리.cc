#include <iostream>
#include <vector>

using namespace std;

int N;
int nodeToRemove;
int answer = 0;
vector<vector<int>> tree;
vector<bool> visited;

void dfs(int cur)
{
    //자식이 없으면 리프 노드
    if (0 == tree[cur].size())
    {
        answer++;
        return;
    }
    
    //자식이 하나인데 지워야 할 노드라면 현재 노드가 리프 노드가 됨
    if (1 == tree[cur].size() && nodeToRemove == tree[cur][0])
    {
        answer++;
        return;
    }
    
    for (int i = 0; tree[cur].size() > i; i++)
    {
        auto next = tree[cur][i];
        //다음 노드를 방문하지 않았으면서 지워야 할 노드가 아닐 때 방문
        if (!visited[next] && nodeToRemove != next)
        {
            visited[next] = true;
            dfs(next);
        }
    }
}

int main()
{
    cin >> N;
    
    int root;
    tree.assign(N, vector<int>(0));
    for (int i = 0; N > i; i++)
    {
        int input;
        cin >> input;
        
        //입력이 -1이라면 루트 노드
        if (-1 == input) root = i;
        else
            tree[input].emplace_back(i);
    }
    
    cin >> nodeToRemove;
    
    if (nodeToRemove != root)
    {
        visited.assign(N, false);
        visited[root] = true;
        dfs(root);
    }
    
    cout << answer<<"\n";
    
    return 0;
}
