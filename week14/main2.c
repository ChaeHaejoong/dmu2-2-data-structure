int connected() {
    int v, cnum = 0;
    for (v = 0; v < n; v++) {
        if (already_visited[v] == 0) {
            dfs(v);
            cnum++;
            printf("\n");
        }

        return cnum;
    }
}

