#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODIGO 16384
#define MAX_TOKENS 2048
#define MAX_LEXEMA 64
#define MAX_SIMBOLOS 256

/* =========================================================================
 * DEFINIÇÕES DE ESTRUTURAS (TOKENS E TABELA DE SÍMBOLOS)
 * ========================================================================= */

typedef enum {
    TOK_VAR,
    TOK_MOSTRAR,
    TOK_SE,
    TOK_ENTAO,
    TOK_FIM,
    TOK_ID,
    TOK_NUM,
    TOK_MAIS,
    TOK_MENOS,
    TOK_MULT,
    TOK_DIV,
    TOK_ATRIB,
    TOK_MAIOR,
    TOK_MENOR,
    TOK_ABRE_PAR,
    TOK_FECHA_PAR,
    TOK_PONTO_VIRG,
    TOK_EOF
} TipoToken;

typedef struct {
    TipoToken tipo;
    char lexema[MAX_LEXEMA];
    int linha;
} Token;

typedef struct {
    char nome[MAX_LEXEMA];
    int valor;
    int inicializada;
} Simbolo;

/* Variáveis Globais do Compilador/Interpretador */
Token lista_tokens[MAX_TOKENS];
int total_tokens = 0;
int pos_token = 0;

Simbolo tabela_simbolos[MAX_SIMBOLOS];
int total_simbolos = 0;

const char* nome_token(TipoToken tipo) {
    switch (tipo) {
        case TOK_VAR:        return "PALAVRA_RESERVADA (var)";
        case TOK_MOSTRAR:    return "PALAVRA_RESERVADA (mostrar)";
        case TOK_SE:         return "PALAVRA_RESERVADA (se)";
        case TOK_ENTAO:      return "PALAVRA_RESERVADA (entao)";
        case TOK_FIM:        return "PALAVRA_RESERVADA (fim)";
        case TOK_ID:         return "IDENTIFICADOR";
        case TOK_NUM:        return "NUMERO";
        case TOK_MAIS:       return "OPERADOR (+)";
        case TOK_MENOS:      return "OPERADOR (-)";
        case TOK_MULT:       return "OPERADOR (*)";
        case TOK_DIV:        return "OPERADOR (/)";
        case TOK_ATRIB:      return "OPERADOR (=)";
        case TOK_MAIOR:      return "OPERADOR (>)";
        case TOK_MENOR:      return "OPERADOR (<)";
        case TOK_ABRE_PAR:   return "DELIMITADOR (()";
        case TOK_FECHA_PAR:  return "DELIMITADOR ())";
        case TOK_PONTO_VIRG: return "DELIMITADOR (;)";
        case TOK_EOF:        return "FIM_DE_ARQUIVO (EOF)";
        default:             return "DESCONHECIDO";
    }
}

/* =========================================================================
 * PASSO 1: LEITURA DO ARQUIVO E PRÉ-PROCESSAMENTO
 * ========================================================================= */

void ler_e_preprocessar(const char* nome_arquivo, char* saida) {
    FILE* f = fopen(nome_arquivo, "r");
    if (!f) {
        fprintf(stderr, "[ERRO FATAL] Nao foi possivel abrir o arquivo '%s'.\n", nome_arquivo);
        exit(1);
    }

    char bruto[MAX_CODIGO];
    size_t n = fread(bruto, 1, MAX_CODIGO - 1, f);
    bruto[n] = '\0';
    fclose(f);

    int i = 0, j = 0;
    int espaco_pendente = 0;

    while (bruto[i] != '\0') {
        /* Remove comentarios iniciados com '#' ate o fim da linha */
        if (bruto[i] == '#') {
            while (bruto[i] != '\0' && bruto[i] != '\n') {
                i++;
            }
            continue;
        }

        /* Preserva quebras de linha para contagem exata de linha nos erros */
        if (bruto[i] == '\n') {
            saida[j++] = '\n';
            espaco_pendente = 0;
            i++;
            continue;
        }

        /* Normaliza multiplos espacos e tabulacoes em um unico espaco */
        if (bruto[i] == ' ' || bruto[i] == '\t' || bruto[i] == '\r') {
            if (j > 0 && saida[j - 1] != '\n') {
                espaco_pendente = 1;
            }
            i++;
            continue;
        }

        if (espaco_pendente) {
            saida[j++] = ' ';
            espaco_pendente = 0;
        }
        saida[j++] = bruto[i++];
    }
    saida[j] = '\0';
}

/* =========================================================================
 * PASSO 2: ANALISADOR LÉXICO (SCANNER)
 * ========================================================================= */

void adicionar_token(TipoToken tipo, const char* lexema, int linha) {
    if (total_tokens >= MAX_TOKENS) {
        fprintf(stderr, "[ERRO LEXICO] Limite maximo de tokens excedido.\n");
        exit(1);
    }
    lista_tokens[total_tokens].tipo = tipo;
    strncpy(lista_tokens[total_tokens].lexema, lexema, MAX_LEXEMA - 1);
    lista_tokens[total_tokens].lexema[MAX_LEXEMA - 1] = '\0';
    lista_tokens[total_tokens].linha = linha;
    total_tokens++;
}

TipoToken verificar_palavra_reservada(const char* lexema) {
    if (strcmp(lexema, "var") == 0)     return TOK_VAR;
    if (strcmp(lexema, "mostrar") == 0) return TOK_MOSTRAR;
    if (strcmp(lexema, "se") == 0)      return TOK_SE;
    if (strcmp(lexema, "entao") == 0)   return TOK_ENTAO;
    if (strcmp(lexema, "fim") == 0)     return TOK_FIM;
    return TOK_ID;
}

void analisar_lexico(const char* codigo) {
    int i = 0;
    int linha = 1;

    while (codigo[i] != '\0') {
        char c = codigo[i];

        if (c == '\n') {
            linha++;
            i++;
            continue;
        }
        if (isspace((unsigned char)c)) {
            i++;
            continue;
        }

        /* Identificadores e Palavras Reservadas */
        if (isalpha((unsigned char)c) || c == '_') {
            char buffer[MAX_LEXEMA];
            int k = 0;
            while (isalnum((unsigned char)codigo[i]) || codigo[i] == '_') {
                if (k < MAX_LEXEMA - 1) {
                    buffer[k++] = codigo[i];
                }
                i++;
            }
            buffer[k] = '\0';
            TipoToken tipo = verificar_palavra_reservada(buffer);
            adicionar_token(tipo, buffer, linha);
            continue;
        }

        /* Numeros Inteiros */
        if (isdigit((unsigned char)c)) {
            char buffer[MAX_LEXEMA];
            int k = 0;
            while (isdigit((unsigned char)codigo[i])) {
                if (k < MAX_LEXEMA - 1) {
                    buffer[k++] = codigo[i];
                }
                i++;
            }
            /* Rejeita numero colado em letra (ex: 123abc) */
            if (isalpha((unsigned char)codigo[i])) {
                fprintf(stderr, "[ERRO LEXICO - Linha %d] Identificador malformado iniciado por numero.\n", linha);
                exit(1);
            }
            buffer[k] = '\0';
            adicionar_token(TOK_NUM, buffer, linha);
            continue;
        }

        /* Operadores e Delimitadores */
        switch (c) {
            case '+': adicionar_token(TOK_MAIS, "+", linha); break;
            case '-': adicionar_token(TOK_MENOS, "-", linha); break;
            case '*': adicionar_token(TOK_MULT, "*", linha); break;
            case '/': adicionar_token(TOK_DIV, "/", linha); break;
            case '=': adicionar_token(TOK_ATRIB, "=", linha); break;
            case '>': adicionar_token(TOK_MAIOR, ">", linha); break;
            case '<': adicionar_token(TOK_MENOR, "<", linha); break;
            case '(': adicionar_token(TOK_ABRE_PAR, "(", linha); break;
            case ')': adicionar_token(TOK_FECHA_PAR, ")", linha); break;
            case ';': adicionar_token(TOK_PONTO_VIRG, ";", linha); break;
            default:
                fprintf(stderr, "[ERRO LEXICO - Linha %d] Caractere invalido ou simbolo desconhecido: '%c'\n", linha, c);
                exit(1);
        }
        i++;
    }

    adicionar_token(TOK_EOF, "EOF", linha);
}

void imprimir_tokens() {
    printf("=== LISTA DE TOKENS RECONHECIDOS ===\n");
    for (int i = 0; i < total_tokens; i++) {
        printf("Linha %02d | %-28s | Lexema: '%s'\n",
               lista_tokens[i].linha,
               nome_token(lista_tokens[i].tipo),
               lista_tokens[i].lexema);
    }
    printf("====================================\n\n");
}

/* =========================================================================
 * PASSO 3 (PARTE B): ANALISADOR SEMÂNTICO (TABELA DE SÍMBOLOS)
 * ========================================================================= */

int buscar_simbolo(const char* nome) {
    for (int i = 0; i < total_simbolos; i++) {
        if (strcmp(tabela_simbolos[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

void declarar_variavel(const char* nome, int linha) {
    if (buscar_simbolo(nome) != -1) {
        fprintf(stderr, "[ERRO SEMANTICO - Linha %d] Declaracao duplicada da variavel '%s'.\n", linha, nome);
        exit(1);
    }
    strcpy(tabela_simbolos[total_simbolos].nome, nome);
    tabela_simbolos[total_simbolos].valor = 0;
    tabela_simbolos[total_simbolos].inicializada = 0;
    total_simbolos++;
}

void atribuir_variavel(const char* nome, int valor, int linha) {
    int idx = buscar_simbolo(nome);
    if (idx == -1) {
        fprintf(stderr, "[ERRO SEMANTICO - Linha %d] Variavel '%s' utilizada sem declaracao previa.\n", linha, nome);
        exit(1);
    }
    tabela_simbolos[idx].valor = valor;
    tabela_simbolos[idx].inicializada = 1;
}

int obter_valor_variavel(const char* nome, int linha) {
    int idx = buscar_simbolo(nome);
    if (idx == -1) {
        fprintf(stderr, "[ERRO SEMANTICO - Linha %d] Variavel '%s' lida antes de ser declarada.\n", linha, nome);
        exit(1);
    }
    return tabela_simbolos[idx].valor;
}

/* =========================================================================
 * PASSO 3 (PARTE A): ANALISADOR SINTÁTICO DESCENDENTE RECURSIVO + EXECUÇÃO
 * ========================================================================= */

Token token_atual() {
    return lista_tokens[pos_token];
}

void consumir(TipoToken esperado, const char* mensagem_erro) {
    if (token_atual().tipo == esperado) {
        pos_token++;
    } else {
        fprintf(stderr, "[ERRO SINTATICO - Linha %d] %s (Encontrado: '%s')\n",
                token_atual().linha, mensagem_erro, token_atual().lexema);
        exit(1);
    }
}

/* Protótipos das funções da Gramática Livre de Contexto (GLC) */
void parse_programa();
void parse_lista_cmd(int executar);
void parse_cmd(int executar);
void parse_decl(int executar);
void parse_atrib(int executar);
void parse_saida(int executar);
void parse_cond(int executar);
int parse_cond_expr();
int parse_expr();
int parse_termo();
int parse_fator();

/* Programa -> ListaCmd EOF */
void parse_programa() {
    parse_lista_cmd(1);
    consumir(TOK_EOF, "Esperado fim de arquivo.");
}

/* ListaCmd -> Cmd ListaCmd | epsilon */
void parse_lista_cmd(int executar) {
    while (token_atual().tipo == TOK_VAR ||
           token_atual().tipo == TOK_ID ||
           token_atual().tipo == TOK_MOSTRAR ||
           token_atual().tipo == TOK_SE) {
        parse_cmd(executar);
    }
}

/* Cmd -> Decl | Atrib | Saida | Cond */
void parse_cmd(int executar) {
    TipoToken t = token_atual().tipo;
    if (t == TOK_VAR) {
        parse_decl(executar);
    } else if (t == TOK_ID) {
        parse_atrib(executar);
    } else if (t == TOK_MOSTRAR) {
        parse_saida(executar);
    } else if (t == TOK_SE) {
        parse_cond(executar);
    } else {
        fprintf(stderr, "[ERRO SINTATICO - Linha %d] Comando invalido iniciado por '%s'.\n",
                token_atual().linha, token_atual().lexema);
        exit(1);
    }
}

/* Decl -> 'var' ID ';' */
void parse_decl(int executar) {
    consumir(TOK_VAR, "Esperado 'var'.");
    Token id = token_atual();
    consumir(TOK_ID, "Esperado identificador apos 'var'.");
    consumir(TOK_PONTO_VIRG, "Esperado ';' apos declaracao de variavel.");

    if (executar) {
        declarar_variavel(id.lexema, id.linha);
    }
}

/* Atrib -> ID '=' Expr ';' */
void parse_atrib(int executar) {
    Token id = token_atual();
    consumir(TOK_ID, "Esperado identificador.");
    consumir(TOK_ATRIB, "Esperado '=' na atribuicao.");
    int val = parse_expr();
    consumir(TOK_PONTO_VIRG, "Esperado ';' ao final da atribuicao.");

    if (executar) {
        atribuir_variavel(id.lexema, val, id.linha);
    } else {
        /* Mesmo dentro de bloco 'se' falso, valida semanticamente se a variavel existe */
        if (buscar_simbolo(id.lexema) == -1) {
            fprintf(stderr, "[ERRO SEMANTICO - Linha %d] Variavel '%s' utilizada sem declaracao previa.\n",
                    id.linha, id.lexema);
            exit(1);
        }
    }
}

/* Saida -> 'mostrar' Expr ';' */
void parse_saida(int executar) {
    consumir(TOK_MOSTRAR, "Esperado 'mostrar'.");
    int val = parse_expr();
    consumir(TOK_PONTO_VIRG, "Esperado ';' apos comando 'mostrar'.");

    if (executar) {
        printf("[SAIDA DO PROGRAMA] >> %d\n", val);
    }
}

/* Cond -> 'se' '(' CondExpr ')' 'entao' ListaCmd 'fim' ';' */
void parse_cond(int executar) {
    consumir(TOK_SE, "Esperado 'se'.");
    consumir(TOK_ABRE_PAR, "Esperado '(' apos 'se'.");
    int condicao = parse_cond_expr();
    consumir(TOK_FECHA_PAR, "Esperado ')' apos expressao condicional.");
    consumir(TOK_ENTAO, "Esperado 'entao' apos ')'.");

    parse_lista_cmd(executar && condicao);

    consumir(TOK_FIM, "Esperado 'fim' para encerrar bloco 'se'.");
    consumir(TOK_PONTO_VIRG, "Esperado ';' apos 'fim'.");
}

/* CondExpr -> Expr ('>' | '<') Expr */
int parse_cond_expr() {
    int esq = parse_expr();
    TipoToken op = token_atual().tipo;
    if (op == TOK_MAIOR || op == TOK_MENOR) {
        pos_token++;
    } else {
        fprintf(stderr, "[ERRO SINTATICO - Linha %d] Esperado operador relacional '>' ou '<'.\n",
                token_atual().linha);
        exit(1);
    }
    int dir = parse_expr();
    return (op == TOK_MAIOR) ? (esq > dir) : (esq < dir);
}

/* Expr -> Termo (('+' | '-') Termo)* */
int parse_expr() {
    int resultado = parse_termo();
    while (token_atual().tipo == TOK_MAIS || token_atual().tipo == TOK_MENOS) {
        TipoToken op = token_atual().tipo;
        pos_token++;
        int dir = parse_termo();
        if (op == TOK_MAIS) resultado += dir;
        else resultado -= dir;
    }
    return resultado;
}

/* Termo -> Fator (('*' | '/') Fator)* */
int parse_termo() {
    int resultado = parse_fator();
    while (token_atual().tipo == TOK_MULT || token_atual().tipo == TOK_DIV) {
        TipoToken op = token_atual().tipo;
        int linha_op = token_atual().linha;
        pos_token++;
        int dir = parse_fator();
        if (op == TOK_MULT) {
            resultado *= dir;
        } else {
            if (dir == 0) {
                fprintf(stderr, "[ERRO SEMANTICO - Linha %d] Divisao por zero detectada.\n", linha_op);
                exit(1);
            }
            resultado /= dir;
        }
    }
    return resultado;
}

/* Fator -> '(' Expr ')' | NUM | ID */
int parse_fator() {
    Token t = token_atual();
    if (t.tipo == TOK_ABRE_PAR) {
        pos_token++;
        int val = parse_expr();
        consumir(TOK_FECHA_PAR, "Esperado ')' para fechar expressao.");
        return val;
    } else if (t.tipo == TOK_NUM) {
        pos_token++;
        return atoi(t.lexema);
    } else if (t.tipo == TOK_ID) {
        pos_token++;
        return obter_valor_variavel(t.lexema, t.linha);
    } else {
        fprintf(stderr, "[ERRO SINTATICO - Linha %d] Fator inesperado '%s' na expressao.\n",
                t.linha, t.lexema);
        exit(1);
    }
}

/* =========================================================================
 * FUNÇÃO PRINCIPAL (ORQUESTRAÇÃO DAS FASES)
 * ========================================================================= */

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Uso: %s <arquivo_fonte.flx>\n", argv[0]);
        return 1;
    }

    char codigo_limpo[MAX_CODIGO];

    /* 1. Pré-processamento */
    ler_e_preprocessar(argv[1], codigo_limpo);
    printf("=== CODIGO APOS PRE-PROCESSAMENTO ===\n%s\n=====================================\n\n", codigo_limpo);

    /* 2. Análise Léxica */
    analisar_lexico(codigo_limpo);
    imprimir_tokens();

    /* 3. Análise Sintática, Semântica e Interpretação */
    printf("=== INICIANDO ANALISE SINTATICA, SEMANTICA E EXECUCAO ===\n");
    parse_programa();
    printf("=== COMPILACAO E EXECUCAO CONCLUIDAS COM SUCESSO! ===\n");

    return 0;
}
