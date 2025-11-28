#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// --- DEFINES E CONSTANTES ---
#define TABLE_SIZE 101 // Número primo para a Hash Table
#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 50
#define MAX_DEPT_LEN 30
#define MAX_VERTICES 100 // Para o Grafo

// --- ESTRUTURAS DE DADOS ---

// 1. Estrutura do Usuário (Nó base para todas as estruturas)
typedef struct User {
    int id;
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char department[MAX_DEPT_LEN];
    
    // Ponteiros para Hash Table (Encadeamento Separado)
    struct User *next_hash; 
    
    // Ponteiros para BST
    struct User *left_bst;  
    struct User *right_bst; 
    
    // Índice para o Grafo (simplificação)
    int graph_index; 
} User;

// 2. Hash Table (Array de ponteiros para User)
User *hash_table[TABLE_SIZE];

// 3. BST (Raiz)
User *bst_root = NULL;

// 4. Grafo (Matriz de Adjacência Simplificada)
User *graph_users[MAX_VERTICES]; // Array para armazenar ponteiros para usuários
int adjacency_matrix[MAX_VERTICES][MAX_VERTICES];
int num_vertices = 0;

// --- FUNÇÕES AUXILIARES ---

// Função Hash Simples (para ID)
int hash_function(int id) {
    return id % TABLE_SIZE;
}

// Cria um novo nó de usuário
User *create_user(int id, const char *name, const char *email, const char *dept) {
    User *new_user = (User *)malloc(sizeof(User));
    if (new_user == NULL) {
        perror("Erro ao alocar memória para o usuário");
        exit(EXIT_FAILURE);
    }
    new_user->id = id;
    strncpy(new_user->name, name, MAX_NAME_LEN - 1);
    new_user->name[MAX_NAME_LEN - 1] = '\0';
    strncpy(new_user->email, email, MAX_EMAIL_LEN - 1);
    new_user->email[MAX_EMAIL_LEN - 1] = '\0';
    strncpy(new_user->department, dept, MAX_DEPT_LEN - 1);
    new_user->department[MAX_DEPT_LEN - 1] = '\0';
    
    new_user->next_hash = NULL;
    new_user->left_bst = NULL;
    new_user->right_bst = NULL;
    new_user->graph_index = -1; // Inicialmente fora do grafo
    
    return new_user;
}

void print_user(User *user) {
    if (user) {
        printf("ID: %d, Nome: %s, Email: %s, Dept: %s\n", user->id, user->name, user->email, user->department);
    } else {
        printf("Usuário não encontrado.\n");
    }
}

// --- OPERAÇÕES DA HASH TABLE ---

// Inserção na Hash Table (por ID)
void insert_hash(User *user) {
    int index = hash_function(user->id);
    user->next_hash = hash_table[index];
    hash_table[index] = user;
}

// Busca na Hash Table (por ID)
User *search_hash_by_id(int id) {
    int index = hash_function(id);
    User *current = hash_table[index];
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next_hash;
    }
    return NULL; // Não encontrado
}

// --- OPERAÇÕES DA BST ---

// Inserção na BST (por Nome)
User *insert_bst(User *root, User *user) {
    if (root == NULL) {
        // A BST aponta para o mesmo bloco de memória do usuário criado
        return user;
    }

    // Comparação de strings para ordenação por nome
    if (strcmp(user->name, root->name) < 0) {
        root->left_bst = insert_bst(root->left_bst, user);
    } else if (strcmp(user->name, root->name) > 0) {
        root->right_bst = insert_bst(root->right_bst, user);
    }
    // Ignora se o nome for igual
    return root;
}

// Busca na BST (por Nome)
User *search_bst_by_name(User *root, const char *name) {
    if (root == NULL) {
        return NULL;
    }
    int cmp = strcmp(name, root->name);
    if (cmp == 0) {
        return root;
    } else if (cmp < 0) {
        return search_bst_by_name(root->left_bst, name);
    } else {
        return search_bst_by_name(root->right_bst, name);
    }
}

// Listagem ordenada (In-Order Traversal)
void inorder_bst(User *root) {
    if (root != NULL) {
        inorder_bst(root->left_bst);
        print_user(root);
        inorder_bst(root->right_bst);
    }
}

// --- OPERAÇÕES DO GRAFO (Simplificado) ---

// Adiciona usuário ao Grafo
void add_user_to_graph(User *user) {
    if (num_vertices < MAX_VERTICES) {
        user->graph_index = num_vertices;
        graph_users[num_vertices] = user;
        // Inicializa a linha e coluna da matriz de adjacência
        for (int i = 0; i < MAX_VERTICES; i++) {
            adjacency_matrix[num_vertices][i] = 0;
            adjacency_matrix[i][num_vertices] = 0;
        }
        num_vertices++;
    } else {
        printf("Limite de vértices do grafo atingido.\n");
    }
}

// Adiciona relação (aresta) entre dois usuários por ID
void add_relationship(int id1, int id2) {
    User *u1 = search_hash_by_id(id1);
    User *u2 = search_hash_by_id(id2);

    if (u1 && u2 && u1->graph_index != -1 && u2->graph_index != -1) {
        int i = u1->graph_index;
        int j = u2->graph_index;
        adjacency_matrix[i][j] = 1; // Relação de i para j
        adjacency_matrix[j][i] = 1; // Relação de j para i (Grafo não-direcionado)
        printf("Relação adicionada entre %s e %s.\n", u1->name, u2->name);
    } else {
        printf("Erro: Um ou ambos usuários não encontrados ou não estão no grafo.\n");
    }
}

// --- ALGORITMO DE ORDENAÇÃO (MERGE SORT) ---

// Função para juntar dois sub-arrays ordenados (parte do Merge Sort)
void merge(User **arr, int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    // Cria arrays temporários
    User **L = (User **)malloc(n1 * sizeof(User *));
    User **R = (User **)malloc(n2 * sizeof(User *));

    // Copia dados para os arrays temporários L[] e R[]
    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    // Merge dos arrays temporários de volta para arr[l..r]
    i = 0; // Índice inicial do primeiro sub-array
    j = 0; // Índice inicial do segundo sub-array
    k = l; // Índice inicial do sub-array mesclado
    while (i < n1 && j < n2) {
        // Ordena por ID (critério de ordenação)
        if (L[i]->id <= R[j]->id) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Copia os elementos restantes de L[], se houver
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copia os elementos restantes de R[], se houver
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

// Função principal do Merge Sort
void merge_sort(User **arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort(arr, l, m);
        merge_sort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// --- OPERAÇÃO PRINCIPAL: INSERÇÃO NO FRAMEWORK ---

void framework_insert_user(int id, const char *name, const char *email, const char *dept) {
    // 1. Cria o nó de usuário
    User *new_user = create_user(id, name, email, dept);

    // 2. Insere na Hash Table (para busca por ID)
    insert_hash(new_user);

    // 3. Insere na BST (para busca e listagem por Nome)
    bst_root = insert_bst(bst_root, new_user);

    // 4. Adiciona ao Grafo (para modelagem de relações)
    add_user_to_graph(new_user);
}

// --- FUNÇÃO DE DEMONSTRAÇÃO ---

int main() {
    // Inicialização
    for (int i = 0; i < TABLE_SIZE; i++) {
        hash_table[i] = NULL;
    }
    
    printf("=== FRAMEWORK DE VALIDAÇÃO DE USUÁRIOS (REVISADO) ===\n\n");

    // 1. INSERÇÃO DE USUÁRIOS (Simulando os colaboradores)
    printf("1. Inserindo Usuários no Framework:\n");
    framework_insert_user(101, "Joao Rafael", "joao.rafael@email.com", "ADS");
    framework_insert_user(205, "Jose Ernande", "jose.ernande@email.com", "ADS");
    framework_insert_user(310, "Joao Guilherme", "joao.guilherme@email.com", "ADS");
    framework_insert_user(402, "Cicero Emanuel", "cicero.emanuel@email.com", "ADS");
    framework_insert_user(500, "Ana Maria", "ana.maria@email.com", "RH");
    printf("\n");

    // 2. BUSCA RÁPIDA POR ID (Hash Table)
    printf("2. Busca Rápida por ID (Hash Table - O(1)):\n");
    User *found_id = search_hash_by_id(310);
    printf("Buscando ID 310: ");
    print_user(found_id);
    printf("\n");

    // 3. BUSCA POR NOME (BST)
    printf("3. Busca por Nome (BST - O(log n)):\n");
    User *found_name = search_bst_by_name(bst_root, "Joao Rafael");
    printf("Buscando Nome 'Joao Rafael': ");
    print_user(found_name);
    printf("\n");

    // 4. LISTAGEM ORDENADA POR NOME (BST In-Order Traversal)
    printf("4. Listagem Ordenada por Nome (BST):\n");
    inorder_bst(bst_root);
    printf("\n");

    // 5. DEMONSTRAÇÃO DE ORDENAÇÃO (Merge Sort)
    printf("5. Demonstração de Ordenação (Merge Sort por ID):\n");
    // Coleta todos os usuários do Grafo para um array de ponteiros
    User *all_users[MAX_VERTICES];
    int count = 0;
    for (int i = 0; i < num_vertices; i++) {
        all_users[count++] = graph_users[i];
    }

    printf("Lista Original (por ordem de inserção no Grafo):\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d, Nome: %s\n", all_users[i]->id, all_users[i]->name);
    }

    merge_sort(all_users, 0, count - 1);

    printf("\nLista Ordenada (Merge Sort por ID):\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d, Nome: %s\n", all_users[i]->id, all_users[i]->name);
    }
    printf("\n");

    // 6. DEMONSTRAÇÃO DE GRAFO
    printf("6. Demonstração de Grafo (Relações):\n");
    add_relationship(101, 205); // Joao Rafael e Jose Ernande
    add_relationship(101, 310); // Joao Rafael e Joao Guilherme
    add_relationship(205, 402); // Jose Ernande e Cicero Emanuel
    
    printf("\nMatriz de Adjacência (Simplificada):\n");
    printf("   ");
    for(int i = 0; i < num_vertices; i++) {
        printf("%4d", graph_users[i]->id);
    }
    printf("\n");
    for(int i = 0; i < num_vertices; i++) {
        printf("%4d", graph_users[i]->id);
        for(int j = 0; j < num_vertices; j++) {
            printf("%4d", adjacency_matrix[i][j]);
        }
        printf("\n");
    }
    
    // --- LIMPEZA DE MEMÓRIA (Simplificada) ---
    // A limpeza completa de memória de todas as estruturas é crucial em um projeto real em C.
    // O código abaixo libera apenas os nós da Hash Table, que são os blocos de memória originais.
    for (int i = 0; i < TABLE_SIZE; i++) {
        User *current = hash_table[i];
        while (current != NULL) {
            User *temp = current;
            current = current->next_hash;
            free(temp);
        }
    }
    
    printf("\nPrograma encerrado com sucesso! (Memória liberada).\n");

    return 0;
}
