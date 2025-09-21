#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 100

void limparArray(int *qtde) { //zerar a qtd do array pra evitar printar saídas repetidas no menu
    *qtde = 0;
}

void imprimir (int *vetor, int qtde) {
    int i;
    for (i = 0; i < qtde; i++) {
        printf("%d ", vetor[i]);
    }
}

int pesquisar (int *vetor, int qtde, int pesq) {
    int i;
    for (i = 0; i < qtde; i++) {
        if (vetor[i] == pesq) {
            return i;
        }
    }
    return -1;
}

void remover (int *vetor, int *qtde, int pos) {
    int i;
    for (i = pos; i < *qtde- 1; i++) {
        vetor[i] = vetor[i+1];
    }
    (*qtde)--;
}

void inserirConjunto(int *vetor, int *qtde) {
    char cont;
    int valor;
    do {
        scanf("%d", &valor);
        if (pesquisar(vetor, *qtde, valor) == -1){
            vetor[*qtde]= valor;
            (*qtde)++;
        } else { 
            printf("O número já existe nesse conjunto!\n");
        }
        printf("Deseja continuar? ");
        scanf(" %c", &cont);
    } while ( toupper(cont) == 'S');
}

void uniao(int *vetorA, int *vetorB, int * vetorUniao, int qtdA, int qtdB, int * qtdUniao){
    int i, pesq;
    for (i = 0; i < qtdA; i++){
        vetorUniao[*qtdUniao] = vetorA[i];
        (*qtdUniao)++;
    }
    for (i = 0; i < qtdB; i++){
        pesq = pesquisar(vetorUniao, *qtdUniao, vetorB[i]);
        if (pesq == -1){
            vetorUniao[*qtdUniao] = vetorB[i];
            (*qtdUniao)++;
        }
    }
}

void intersecao(int * vetorA, int * vetorB, int * vetorIntersecao, int qtdA, int qtdB, int * qtdIntersecao){
    int i, pesq;
    for (i = 0; i < qtdA; i++){
        pesq = pesquisar(vetorB, qtdB, vetorA[i]);
        if (pesq != -1){
            vetorIntersecao[*qtdIntersecao] = vetorA[i];
            (*qtdIntersecao)++;
        }
    }
}

void diferenca(int * vetorA, int * vetorB, int * vetorDiferenca, int qtdA, int qtdB, int * qtdDiferenca){
    int i, pesq;
    for (i = 0; i < qtdA; i++){
        pesq = pesquisar(vetorB, qtdB, vetorA[i]);
        if (pesq == -1){
            vetorDiferenca[*qtdDiferenca] = vetorA[i];
            (*qtdDiferenca)++;
        }
    }
}

void diferencaSimetrica(int * vetorA, int * vetorB, int * vetorDiferencaSimetrica, int qtdA, int qtdB, int * qtdDiferencaSimetrica){
    int vetorAB[MAX], vetorBA[MAX];
    int qtdAB = 0, qtdBA = 0;
    
    diferenca(vetorA, vetorB, vetorAB, qtdA, qtdB, &qtdAB);
    diferenca(vetorB, vetorA, vetorBA, qtdB, qtdA, &qtdBA);
    //uniao das diferencas é a diferenca simetrica
    uniao(vetorAB, vetorBA, vetorDiferencaSimetrica, qtdAB, qtdBA, qtdDiferencaSimetrica);
}
void produtoCartesiano(int *vetorA, int *vetorB, int qtdA, int qtdB) {
    printf("A x B = {");
    for(int i = 0; i < qtdA; i++) {
        for(int j = 0; j < qtdB; j++) {
            printf("(%d,%d)", vetorA[i], vetorB[j]);
            if(i < qtdA-1 || j < qtdB-1) printf(", ");
        }
    }
    printf("}\n");
}

int main() {
    int opcao, conjA[MAX], conjB[MAX], conjUniao[MAX], conjIntersecao[MAX], conjDiferencaAB[MAX], conjDiferencaBA[MAX], conjDiferencaSimetrica[MAX];
    int qtdA = 0, qtdB = 0, qtdUniao = 0, qtdIntersecao = 0, qtdDiferencaAB = 0, qtdDiferencaBA = 0, qtdDiferencaSimetrica = 0;
    
    do {
        
        printf("=================================================\n");
        printf("          CALCULADORA DE CONJUNTOS\n");
        printf("       Disciplina: Programação II\n");
        printf("=================================================\n\n");
        
        printf("MENU PRINCIPAL:\n");
        printf("1. Inserir conjuntos A e B\n");
        printf("2. A U B (União)\n");
        printf("3. A ∩ B (Interseção)\n");
        printf("4. A - B (Diferença A menos B)\n");
        printf("5. B - A (Diferença B menos A)\n");
        printf("6. A Δ B (Diferença Simétrica)\n");
        printf("7. A x B (Produto Cartesiano)\n");
        printf("8. Visualizar conjuntos atuais\n");
        printf("0. Sair\n");
        printf("-------------------------------------------------\n");
        printf("Escolha uma opção: ");
        
        // Lê a opção do usuário
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                printf("\n>>> Opção selecionada: Inserir conjuntos A e B\n");
                printf("Conjunto A:\n"); 
                inserirConjunto(conjA, &qtdA);
                printf("Conjunto B:\n");
                inserirConjunto(conjB, &qtdB);
                break;
                
            case 2:
                printf("\n>>> Opção selecionada: A U B (União)\n");
                limparArray(&qtdUniao);
                uniao(conjA, conjB, conjUniao, qtdA, qtdB, &qtdUniao);
                imprimir(conjUniao, qtdUniao);
                break;
                
            case 3:
                printf("\n>>> Opção selecionada: A ∩ B (Interseção)\n");
                limparArray(&qtdIntersecao);
                intersecao(conjA, conjB, conjIntersecao, qtdA, qtdB, &qtdIntersecao);
                imprimir(conjIntersecao, qtdIntersecao);
                break;
                
            case 4:
                printf("\n>>> Opção selecionada: A - B (Diferença A menos B)\n");
                limparArray(&qtdDiferencaAB);
                diferenca(conjA, conjB, conjDiferencaAB, qtdA, qtdB, &qtdDiferencaAB);
                imprimir(conjDiferencaAB, qtdDiferencaAB);
                break;
                
            case 5:
                printf("\n>>> Opção selecionada: B - A (Diferença B menos A)\n");
                limparArray(&qtdDiferencaBA);
                diferenca(conjB, conjA, conjDiferencaBA, qtdB, qtdA, &qtdDiferencaBA);
                imprimir(conjDiferencaBA, qtdDiferencaBA);
                break;
                
            case 6:
                printf("\n>>> Opção selecionada: A Δ B (Diferença Simétrica)\n");
                limparArray(&qtdDiferencaSimetrica);
                diferencaSimetrica(conjA, conjB, conjDiferencaSimetrica, qtdA, qtdB, &qtdDiferencaSimetrica);
                imprimir(conjDiferencaSimetrica, qtdDiferencaSimetrica);
                break;
                
            case 7:
                printf("\n>>> Opção selecionada: A x B (Produto Cartesiano)\n");
                produtoCartesiano(conjA, conjB, qtdA, qtdB);
                break;
                
            case 8:
                printf("Conjunto A: ");
                if(qtdA == 0) printf("(vazio)");
                else imprimir(conjA, qtdA);
                printf("\nConjunto B: ");
                if(qtdB == 0) printf("(vazio)");
                else imprimir(conjB, qtdB);
                printf("\n");
                break;
            case 0:
                break;
                
            default:
                printf("\n>>> ERRO: Opção inválida!\n");
                printf("Por favor, escolha uma opção entre 0 e 8.\n");
                break;
        }
        
        if(opcao != 0) {
            printf("\nPressione Enter para continuar...");
            getchar(); 
            getchar(); 
        }
        
    } while(opcao != 0);
    
    return 0;
}