#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

#define MAX_PECAS 15
#define QTD_SETORES 6
#define LINHAS 2
#define COLUNAS 3

#define RESET "\033[0m"
#define LARANJA "\033[38;5;208m"
#define AMARELO "\033[38;5;220m"
#define VERDE "\033[38;5;82m"
#define VERMELHO "\033[38;5;196m"
#define CINZA "\033[38;5;250m"
#define CIANO "\033[38;5;45m"
#define NEGRITO "\033[1m"

typedef struct {
    char nome[40];
    int raridade;       /* 1 comum, 2 incomum, 3 rara, 4 lendaria */
    int conservacao;    /* de 0 a 100 */
    float valor;
    int recuperada;
    int setor;          /* indice de 0 a 5 */
} Peca;

typedef struct {
    float creditos;
    int reputacao;
    int nivel;
    int pecasVendidas;
    int navesRecebidas;
    int ocorrencias;
} Jogador;

const char *nomesSetores[QTD_SETORES] = {
    "DESMONTAGEM", "ARMAZENAMENTO", "RECUPERACAO",
    "COMERCIO", "QUARENTENA", "ADMINISTRACAO"
};

void limparTela(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
#endif
}

void pausar(void) {
    char linha[8];
    printf("\n%sPressione ENTER para continuar...%s", CINZA, RESET);
    fgets(linha, sizeof(linha), stdin);
}

int lerInteiro(const char *mensagem, int minimo, int maximo) {
    char linha[100];
    char *fim;
    long valor;
    while (1) {
        printf("%s", mensagem);
        if (!fgets(linha, sizeof(linha), stdin)) return minimo;
        valor = strtol(linha, &fim, 10);
        while (*fim == ' ' || *fim == '\t') fim++;
        if (fim != linha && (*fim == '\n' || *fim == '\0') && valor >= minimo && valor <= maximo)
            return (int)valor;
        printf("%sEntrada invalida. Digite um numero entre %d e %d.%s\n", VERMELHO, minimo, maximo, RESET);
    }
}

void moldura(const char *titulo) {
    printf("%s+======================================================================+%s\n", LARANJA, RESET);
    printf("%s| %-68s |%s\n", LARANJA, titulo, RESET);
    printf("%s+======================================================================+%s\n", LARANJA, RESET);
}

void cabecalho(void) {
    printf("%s  ____  ____  ____  ___ _____  ___  %s\n", LARANJA, RESET);
    printf("%s / __ \\/ __ \\/ __ \\/ _ \\___  |/ _ \\ %s\n", LARANJA, RESET);
    printf("%s/ /_/ / /_/ / /_/ /  __/ /_/ /  __/ %s\n", LARANJA, RESET);
    printf("%s\\____/\\____/\\____/\\___/____/\\___/ %s\n", LARANJA, RESET);
    printf("%s             FERRO-VELHO INTERGALACTICO%s\n", AMARELO, RESET);
    printf("%s=======================================================================%s\n", LARANJA, RESET);
}

void telaInicial(void) {
    limparTela();
    cabecalho();
    printf("\n%s          [ ESTACAO DE RECICLAGEM - SETOR EXTERNO 07 ]%s\n", CINZA, RESET);
    printf("\n                 .       *          .       *\n");
    printf("          *          .       _________       .\n");
    printf("                       ___/  _   _  \\___\n");
    printf("              ________/___  |_| |_|  ___\\________\n");
    printf("             /  O     O   \\________/   O     O   \\\n");
    printf("             \\___________________________________/\n");
    printf("\n%s                 O QUE E LIXO PODE VALER UMA FORTUNA.%s\n", AMARELO, RESET);
    printf("\n%s                         [ 1 ] INICIAR JOGO%s\n", VERDE, RESET);
    printf("                         [ 2 ] COMO JOGAR\n");
    printf("                         [ 3 ] SOBRE O PROJETO\n");
    printf("                         [ 0 ] SAIR\n\n");
}

void tutorial(void) {
    limparTela(); moldura("MANUAL DO OPERADOR - ORBITA 404");
    printf("\n  1. Receba ofertas de naves e decida se vale a pena desmonta-las.\n");
    printf("  2. Inspecione as pecas para conhecer raridade, conservacao e valor.\n");
    printf("  3. Recupere pecas danificadas pagando o custo da operacao.\n");
    printf("  4. Venda pecas para ganhar creditos e reputacao.\n");
    printf("  5. Eventos aleatorios podem trazer bonus ou prejuizos.\n\n");
    printf("  Objetivo: alcance 5.000 creditos e reputacao 10 para se tornar\n");
    printf("  uma referencia no mercado de sucata espacial.\n");
    pausar();
}

void sobre(void) {
    limparTela(); moldura("SOBRE O PROJETO");
    printf("\n  ORBITA 404 e um simulador de administracao de um ferro-velho\n");
    printf("  intergalactico, desenvolvido em linguagem C.\n\n");
    printf("  O projeto utiliza struct, vetor, matriz, funcoes, ponteiros,\n");
    printf("  condicionais e estruturas de repeticao.\n");
    pausar();
}

const char *textoRaridade(int raridade) {
    switch (raridade) {
        case 1: return "Comum";
        case 2: return "Incomum";
        case 3: return "Rara";
        default: return "Lendaria";
    }
}

void atualizarNivel(Jogador *jogador) {
    int novoNivel = 1 + jogador->reputacao / 3;
    if (novoNivel > 4) novoNivel = 4;
    jogador->nivel = novoNivel;
}

void mostrarStatus(const Jogador *jogador) {
    printf("%sCREDITOS: %.2f cr   REPUTACAO: %d   NIVEL: %d%s\n",
           AMARELO, jogador->creditos, jogador->reputacao, jogador->nivel, RESET);
}

void mostrarSetores(int setores[LINHAS][COLUNAS]) {
    int i, j;
    printf("\n%sMAPA OPERACIONAL - quantidade de pecas por setor%s\n", CIANO, RESET);
    for (i = 0; i < LINHAS; i++) {
        for (j = 0; j < COLUNAS; j++)
            printf("[%d] %-16s: %2d   ", i * COLUNAS + j + 1,
                   nomesSetores[i * COLUNAS + j], setores[i][j]);
        printf("\n");
    }
}

void adicionarPeca(Peca estoque[], int *quantidade, int setores[LINHAS][COLUNAS], Peca nova) {
    if (*quantidade >= MAX_PECAS) return;
    estoque[*quantidade] = nova;
    (*quantidade)++;
    setores[nova.setor / COLUNAS][nova.setor % COLUNAS]++;
}

void receberNave(Peca estoque[], int *quantidade, int setores[LINHAS][COLUNAS], Jogador *jogador) {
    const char *modelos[3] = {"Nave cargueira", "Nave militar", "Nave desconhecida"};
    const float custos[3] = {100.0f, 250.0f, 400.0f};
    const int riscos[3] = {1, 2, 3};
    const char *pecas[3][3] = {
        {"Motor auxiliar", "Compartimento de carga", "Painel de navegacao"},
        {"Motor de combate", "Sistema de comunicacao", "Nucleo energetico"},
        {"Artefato alienigena", "Reator instavel", "Modulo desconhecido"}
    };
    const float valores[3][3] = {
        {150, 180, 220}, {300, 200, 800}, {650, 500, 1000}
    };
    int modelo, i, raridade, conservacao, evento;
    Peca nova;

    limparTela(); moldura("CENTRAL DE RECEBIMENTO DE NAVES");
    mostrarStatus(jogador);
    if (*quantidade > MAX_PECAS - 3) {
        printf("\n%sEstoque sem espaco. Libere pelo menos 3 vagas antes de receber outra nave.%s\n", VERMELHO, RESET);
        pausar(); return;
    }
    modelo = rand() % 3;
    printf("\n%sNOVA TRANSMISSAO DETECTADA!%s\n", AMARELO, RESET);
    printf("Oferta: %s | Custo: %.2f creditos | Risco: %s\n", modelos[modelo], custos[modelo],
           riscos[modelo] == 1 ? "baixo" : (riscos[modelo] == 2 ? "medio" : "alto"));
    printf("\nPecas estimadas:\n");
    for (i = 0; i < 3; i++) printf(" - %s (valor potencial %.2f cr)\n", pecas[modelo][i], valores[modelo][i]);
    printf("\n[1] Aceitar oferta   [0] Recusar oferta\n");
    if (lerInteiro("Escolha: ", 0, 1) == 0) {
        printf("\nOferta recusada. Nenhum credito foi gasto.\n");
        pausar(); return;
    }
    if (jogador->creditos < custos[modelo]) {
        printf("\n%sCreditos insuficientes para aceitar esta oferta.%s\n", VERMELHO, RESET);
        pausar(); return;
    }
    jogador->creditos -= custos[modelo];
    for (i = 0; i < 3; i++) {
        strcpy(nova.nome, pecas[modelo][i]);
        raridade = (modelo == 2 && i == 0) ? 4 : (rand() % 3 + 1);
        conservacao = 35 + rand() % 61;
        nova.raridade = raridade;
        nova.conservacao = conservacao;
        nova.valor = valores[modelo][i] * (0.5f + conservacao / 200.0f) * (1.0f + (raridade - 1) * 0.15f);
        nova.recuperada = 0;
        nova.setor = (modelo == 2 && i == 1) ? 4 : 1;
        adicionarPeca(estoque, quantidade, setores, nova);
    }
    jogador->navesRecebidas++;
    jogador->ocorrencias++;
    printf("\n%sNave recebida! Tres componentes foram adicionados ao estoque.%s\n", VERDE, RESET);
    evento = rand() % 4;
    if (evento == 0) {
        jogador->creditos += 75;
        printf("%sEVENTO: voce encontrou um pequeno lote de creditos no painel da nave. +75 cr.%s\n", VERDE, RESET);
    } else if (evento == 1) {
        jogador->creditos -= 40;
        if (jogador->creditos < 0) jogador->creditos = 0;
        printf("%sALERTA: taxa emergencial de descontaminacao. -40 cr.%s\n", VERMELHO, RESET);
    } else if (evento == 2) {
        jogador->reputacao++;
        printf("%sEVENTO: a comunidade local elogiou sua operacao. +1 reputacao.%s\n", VERDE, RESET);
    } else {
        printf("%sEVENTO: operacao concluida sem imprevistos.%s\n", CINZA, RESET);
    }
    atualizarNivel(jogador);
    pausar();
}

void inspecionarPecas(Peca estoque[], int quantidade) {
    int i;
    limparTela(); moldura("INSPECAO DE COMPONENTES");
    if (quantidade == 0) { printf("\nEstoque vazio. Receba uma nave primeiro.\n"); pausar(); return; }
    for (i = 0; i < quantidade; i++) {
        printf("\n[%d] %s\n", i + 1, estoque[i].nome);
        printf("    Raridade: %-9s Conservacao: %d%%  Valor estimado: %.2f cr\n",
               textoRaridade(estoque[i].raridade), estoque[i].conservacao, estoque[i].valor);
        printf("    Estado: %s\n", estoque[i].recuperada ? "Recuperada" : "Nao recuperada");
    }
    pausar();
}

void recuperarPeca(Peca estoque[], int quantidade, Jogador *jogador) {
    int indice, custo, i;
    limparTela(); moldura("OFICINA DE RECUPERACAO");
    if (quantidade == 0) { printf("\nNao ha pecas para recuperar.\n"); pausar(); return; }
    for (i = 0; i < quantidade; i++)
        printf("%d - %-28s Conservacao: %d%% %s\n", i + 1, estoque[i].nome,
               estoque[i].conservacao, estoque[i].recuperada ? "[RECUPERADA]" : "");
    indice = lerInteiro("\nEscolha a peca (0 cancela): ", 0, quantidade) - 1;
    if (indice < 0) return;
    if (estoque[indice].recuperada || estoque[indice].conservacao >= 95) {
        printf("\nEsta peca nao precisa de recuperacao.\n"); pausar(); return;
    }
    custo = 40 + (100 - estoque[indice].conservacao) / 2;
    printf("Custo da recuperacao: %d creditos.\n", custo);
    if (jogador->creditos < custo) { printf("Creditos insuficientes.\n"); pausar(); return; }
    jogador->creditos -= custo;
    estoque[indice].conservacao += 30;
    if (estoque[indice].conservacao > 100) estoque[indice].conservacao = 100;
    estoque[indice].valor *= 1.25f;
    estoque[indice].recuperada = 1;
    jogador->ocorrencias++;
    if (rand() % 5 == 0) {
        jogador->creditos += 25;
        printf("%sBONUS: material excedente foi reaproveitado. +25 cr.%s\n", VERDE, RESET);
    }
    printf("\n%sPeca recuperada com sucesso! Novo valor: %.2f cr.%s\n", VERDE, estoque[indice].valor, RESET);
    pausar();
}

void negociar(Peca estoque[], int *quantidade, int setores[LINHAS][COLUNAS], Jogador *jogador) {
    int indice, confirmacao, i;
    float oferta;
    int continuar = 1;

    while (continuar) {
        limparTela();
        moldura("MERCADO INTERGALACTICO");
        mostrarStatus(jogador);

        if (*quantidade == 0) {
            printf("\nNao ha pecas disponiveis para venda.\n");
            pausar();
            return;
        }

        printf("\nPECAS DISPONIVEIS PARA VENDA:\n");
        for (i = 0; i < *quantidade; i++) {
            printf("%2d - %-28s | %.2f cr | %s\n",
                   i + 1, estoque[i].nome, estoque[i].valor,
                   estoque[i].recuperada ? "Recuperada" : "Sem recuperacao");
        }

        printf("\nDigite 0 para voltar ao menu principal.\n");
        indice = lerInteiro("Escolha uma peca para negociar: ", 0, *quantidade) - 1;

        if (indice < 0) {
            continuar = 0;
        } else {
            oferta = estoque[indice].valor * (0.75f + (rand() % 41) / 100.0f);
            printf("\nComprador oferece %.2f creditos pela peca %s.\n",
                   oferta, estoque[indice].nome);
            confirmacao = lerInteiro("Aceitar a oferta? [1] Sim [0] Nao: ", 0, 1);

            if (confirmacao) {
                jogador->creditos += oferta;
                jogador->reputacao++;
                jogador->pecasVendidas++;
                setores[estoque[indice].setor / COLUNAS]
                       [estoque[indice].setor % COLUNAS]--;

                for (i = indice; i < *quantidade - 1; i++) {
                    estoque[i] = estoque[i + 1];
                }
                (*quantidade)--;

                atualizarNivel(jogador);
                printf("\nVenda realizada! +%.2f creditos e +1 reputacao.\n",
                       oferta);

                if (*quantidade == 0) {
                    printf("\nVoce vendeu todas as pecas do estoque.\n");
                    continuar = 0;
                } else {
                    printf("\nA lista sera atualizada. Voce pode negociar outra peca.\n");
                }
            } else {
                printf("\nOferta recusada. A peca continua no estoque.\n");
                printf("Voce pode escolher outra peca ou digitar 0 para sair.\n");
            }

            if (continuar) {
                printf("\nPressione ENTER para continuar...");
                {
                    char linha[8];
                    fgets(linha, sizeof(linha), stdin);
                }
            }
        }
    }

    pausar();
}

void consultarEstoque(Peca estoque[], int quantidade, int setores[LINHAS][COLUNAS]) {
    int i;
    limparTela(); moldura("INVENTARIO E SETORES");
    printf("\nPecas armazenadas: %d/%d\n", quantidade, MAX_PECAS);
    mostrarSetores(setores);
    if (quantidade > 0) {
        printf("\nCOMPONENTES NO ESTOQUE:\n");
        for (i = 0; i < quantidade; i++)
            printf("%2d. %-28s | Setor: %s\n", i + 1, estoque[i].nome, nomesSetores[estoque[i].setor]);
    }
    pausar();
}

void relatorio(const Jogador *jogador, int quantidade) {
    limparTela(); moldura("RELATORIO DE DESEMPENHO");
    printf("\n  Creditos disponiveis : %.2f\n", jogador->creditos);
    printf("  Reputacao            : %d\n", jogador->reputacao);
    printf("  Nivel operacional    : %d/4\n", jogador->nivel);
    printf("  Naves recebidas      : %d\n", jogador->navesRecebidas);
    printf("  Pecas vendidas       : %d\n", jogador->pecasVendidas);
    printf("  Pecas no estoque     : %d/%d\n", quantidade, MAX_PECAS);
    printf("  Operacoes realizadas : %d\n", jogador->ocorrencias);
    if (jogador->creditos >= 5000 && jogador->reputacao >= 10)
        printf("\n%sRANK MAXIMO ALCANCADO! Voce e uma lenda do ferro-velho espacial!%s\n", AMARELO, RESET);
    pausar();
}

void jogar(void) {
    Peca estoque[MAX_PECAS];
    int quantidade = 0;
    int setores[LINHAS][COLUNAS] = {{0, 0, 0}, {0, 0, 0}};
    Jogador jogador = {500.0f, 0, 1, 0, 0, 0};
    int opcao;
    do {
        limparTela(); cabecalho();
        mostrarStatus(&jogador);
        printf("\n%s+------------------------ CENTRAL DE OPERACOES -----------------------+%s\n", LARANJA, RESET);
        printf("|  1 - Receber nave                                                    |\n");
        printf("|  2 - Inspecionar pecas                                               |\n");
        printf("|  3 - Recuperar materiais                                             |\n");
        printf("|  4 - Negociar com compradores                                        |\n");
        printf("|  5 - Consultar estoque e setores                                     |\n");
        printf("|  6 - Relatorio do ferro-velho                                        |\n");
        printf("|  0 - Encerrar expediente                                             |\n");
        printf("%s+----------------------------------------------------------------------+%s\n", LARANJA, RESET);
        opcao = lerInteiro("\nSelecione uma operacao: ", 0, 6);
        switch (opcao) {
            case 1: receberNave(estoque, &quantidade, setores, &jogador); break;
            case 2: inspecionarPecas(estoque, quantidade); break;
            case 3: recuperarPeca(estoque, quantidade, &jogador); break;
            case 4: negociar(estoque, &quantidade, setores, &jogador); break;
            case 5: consultarEstoque(estoque, quantidade, setores); break;
            case 6: relatorio(&jogador, quantidade); break;
            case 0: break;
        }
    } while (opcao != 0);
    limparTela(); moldura("EXPEDIENTE ENCERRADO");
    printf("\nObrigado por operar o ORBITA 404.\n");
    printf("Saldo final: %.2f creditos | Reputacao: %d | Pecas vendidas: %d\n",
           jogador.creditos, jogador.reputacao, jogador.pecasVendidas);
    if (jogador.creditos >= 5000 && jogador.reputacao >= 10)
        printf("%sPARABENS! Voce conquistou o titulo de Lenda Intergalactica!%s\n", AMARELO, RESET);
    else
        printf("Continue expandindo seu negocio nas proximas operacoes!\n");
    pausar();
}

int main(void) {
    int opcao;
    setlocale(LC_ALL, "");
    srand((unsigned int)time(NULL));
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    do {
        telaInicial();
        opcao = lerInteiro("Selecione uma opcao: ", 0, 3);
        switch (opcao) {
            case 1: jogar(); break;
            case 2: tutorial(); break;
            case 3: sobre(); break;
            case 0: printf("\nAte a proxima, operador!\n"); break;
        }
    } while (opcao != 0);
    return 0;
}
