# FluxoLang — Interpretador Didatico em C

Projeto desenvolvido para a disciplina de **Compiladores**, implementando em linguagem C todas as etapas fundamentais de processamento de uma linguagem de programacao propria: **pre-processamento, analise lexica, analise sintatica (descendente recursiva), analise semantica (tabela de simbolos) e interpretacao**.

---

## 1. Finalidade e Estrutura da Linguagem

A **FluxoLang (`.flx`)** e uma linguagem imperativa minimalista voltada para declaracao de variaveis inteiras, calculo de expressoes aritmeticas com precedencia de operadores, estruturas condicionais simples e exibicao de resultados.

### Comandos Principais
* `var <id>;` — Declara uma variavel inteira na tabela de simbolos.
* `<id> = <expr>;` — Avalia uma expressao aritmetica e atribui o resultado a variavel.
* `mostrar <expr>;` — Imprime o valor resultante da expressao na saida padrao.
* `se (<expr> >|< <expr>) entao ... fim;` — Executa o bloco interno caso a condicao relacional seja verdadeira.
* `# ...` — Comentario de linha unica (removido na etapa de pre-processamento).

---

## 2. Tokens Reconhecidos (Analise Lexica)

| Categoria | Lexemas | Identificador do Token |
| :--- | :--- | :--- |
| **Palavras Reservadas** | `var`, `mostrar`, `se`, `entao`, `fim` | `TOK_VAR`, `TOK_MOSTRAR`, `TOK_SE`, `TOK_ENTAO`, `TOK_FIM` |
| **Identificadores** | `[a-zA-Z_][a-zA-Z0-9_]*` | `TOK_ID` |
| **Numeros** | `[0-9]+` | `TOK_NUM` |
| **Operadores** | `+`, `-`, `*`, `/`, `=`, `>`, `<` | `TOK_MAIS`, `TOK_MENOS`, `TOK_MULT`, `TOK_DIV`, `TOK_ATRIB`, `TOK_MAIOR`, `TOK_MENOR` |
| **Delimitadores** | `(`, `)`, `;` | `TOK_ABRE_PAR`, `TOK_FECHA_PAR`, `TOK_PONTO_VIRG` |
| **Controle** | Fim de arquivo | `TOK_EOF` |

---

## 3. Gramatica Livre de Contexto (GLC)

A gramatica foi estruturada no formato **LL(1)** (sem recursao a esquerda e com precedencia natural de `*` e `/` sobre `+` e `-`):

```text
Programa  -> ListaCmd EOF
ListaCmd  -> Cmd ListaCmd | epsilon
Cmd       -> Decl | Atrib | Saida | Cond
Decl      -> 'var' ID ';'
Atrib     -> ID '=' Expr ';'
Saida     -> 'mostrar' Expr ';'
Cond      -> 'se' '(' CondExpr ')' 'entao' ListaCmd 'fim' ';'
CondExpr  -> Expr ('>' | '<') Expr
Expr      -> Termo (('+' | '-') Termo)*
Termo     -> Fator (('*' | '/') Fator)*
Fator     -> '(' Expr ')' | NUM | ID
```

---

## 4. Analise Semantica Implementada

O analisador semantico utiliza uma **Tabela de Simbolos** para validar o significado das construcoes aprovadas pelo analisador sintatico:
1. **Verificacao de Declaracao Previa:** Impede a leitura ou atribuicao de variaveis que nao foram previamente declaradas com `var`.
2. **Verificacao de Declaracao Duplicada:** Impede que uma mesma variavel seja declarada duas vezes no escopo.
3. **Verificacao de Divisao por Zero:** Valida semanticamente o divisor antes de executar operacoes de divisao.

### Diferenca entre Erro Sintatico e Erro Semantico
* **Erro Sintatico:** Viola a estrutura formal das producoes da gramatica (ex: `x = 20` sem o `;` final).
* **Erro Semantico:** Respeita perfeitamente a estrutura gramatical, mas viola regras de contexto/significado (ex: `b = a + 5;` onde `b` nunca foi declarado com `var b;`).

---

## 5. Como Compilar e Executar

### Compilacao
```bash
gcc -Wall -Wextra -o fluxolang main.c
```

### Execucao dos Testes
```bash
./fluxolang testes/valido.flx
./fluxolang testes/erro_lexico.flx
./fluxolang testes/erro_sintatico.flx
./fluxolang testes/erro_semantico.flx
```

---

## 6. Apresentacao em Video (Microsoft Teams)

* **Link da Gravacao (com transcricao ativada):** `[INSERIR LINK DO TEAMS AQUI]`

---

## Vídeo de Demonstração

Assista à apresentação completa e execução prática do interpretador FluxoLang (análise léxica, sintática, semântica e testes de erro):

* [Acessar Apresentação no OneDrive (com transcrição)](COLE_AQUI_O_LINK_DO_ONEDRIVE)

---

## Vídeo de Demonstração

Assista à apresentação completa e execução prática do interpretador FluxoLang (análise léxica, sintática, semântica e testes de erro):

* [Acessar Apresentação no OneDrive (com transcrição)](https://pucdegoias-my.sharepoint.com/personal/20232002800861_pucgo_edu_br/_layouts/15/stream.aspx?id=%2Fpersonal%2F20232002800861%5Fpucgo%5Fedu%5Fbr%2FDocuments%2FFluxoLang%5FApresentacao%5FFinal%2Emp4&nav=eyJyZWZlcnJhbEluZm8iOnsicmVmZXJyYWxBcHAiOiJTdHJlYW1XZWJBcHAiLCJyZWZlcnJhbFZpZXciOiJTaGFyZURpYWxvZy1MaW5rIiwicmVmZXJyYWxBcHBQbGF0Zm9ybSI6IldlYiIsInJlZmVycmFsTW9kZSI6InZpZXcifX0&ga=1&referrer=StreamWebApp%2EWeb&referrerScenario=AddressBarCopied%2Eview%2E9acfac83%2D65cd%2D4ecb%2D9949%2D7b9573bdbdef)
