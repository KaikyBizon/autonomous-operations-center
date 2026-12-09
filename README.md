# Central de Operações Autônomas (Setor VX27)

Sistema em **C**, executado no terminal, para cadastrar e acompanhar **operadores** e os **equipamentos autônomos** (drones, câmeras, cancelas e catracas) sob responsabilidade de cada um, organizados por setor.

![Linguagem](https://img.shields.io/badge/linguagem-C-blue)
![Plataforma](https://img.shields.io/badge/plataforma-Windows-lightgrey)
![Licença](https://img.shields.io/badge/licença-MIT-green)

## Funcionalidades

- Cadastro de operadores e de equipamentos, com validação de todos os campos
- Vínculo automático entre equipamento ativo e operador responsável
- Controle de carga: o nível do operador define quantos equipamentos ele pode operar ao mesmo tempo
- Atualização de cadastros e desativação (remoção) de registros
- Consultas rápidas por operador, equipamento e setor
- Relatórios operacionais em tabelas formatadas no terminal

## Estrutura do projeto

```
.
├── central_cadastro_func.c    # Programa completo (menu, regras de negócio e relatórios)
├── vetor_teste_operario.c     # Vetor com 50 operadores para testes
├── LICENSE                    # Licença MIT
└── README.md
```

## Compilação e execução

### Pré-requisitos

- Compilador C (GCC/MinGW, Clang ou similar)
- **Windows**: o programa usa `system("cls")` para limpar a tela

### Compilar e executar

```bash
gcc central_cadastro_func.c -o central
./central          # Linux / macOS
central.exe        # Windows
```

> **Linux/macOS:** substitua todas as ocorrências de `system("cls")` por `system("clear")` no código-fonte e troque o locale por `"pt_BR.UTF-8"`.
>
> **Acentuação no Windows:** se os acentos aparecerem incorretos no terminal, rode `chcp 65001` antes de executar o programa.

## Como usar

O menu principal oferece:

```
1. Cadastrar operador
2. Cadastrar equipamento
3. Atualizar cadastro
4. Consultar registro
5. Gerar relatório operacional
6. Finalizar programa
```

### Operadores

| Campo | Regra |
|-------|-------|
| ID | Gerado automaticamente (1000 a 1049), no menor número livre. Limite de **50 operadores** |
| Nome | Entre 3 e 70 caracteres |
| Setor | 2 letras + 2 números (ex.: `TI01`) |
| Nível operacional | 1 - Básico, 2 - Intermediário, 3 - Supervisor técnico |
| Status | 1 - Ativo, 2 - Ocupado, 3 - Inativo, 4 - Bloqueado |
| Operações realizadas | Inteiro maior ou igual a 0 |

### Equipamentos

| Campo | Regra |
|-------|-------|
| ID | Gerado automaticamente em sequência (`A00` a `A99`, depois `B00` a `B49`). Limite de **150 equipamentos** |
| Setor | 2 letras + 2 números (ex.: `TI01`) |
| Estado | 1 - Ativo, 2 - Inativo, 3 - Manutenção |
| Tipo | 1 - Drone, 2 - Câmera, 3 - Cancela de acesso, 4 - Catraca digital |
| Prioridade | 1 - Baixa, 2 - Média, 3 - Alta |
| Operador responsável | Obrigatório quando o estado é **Ativo** |

### Regras de negócio

- **Nível = capacidade.** O nível operacional é o número máximo de equipamentos simultâneos: Básico (1), Intermediário (2) e Supervisor técnico (3).
- **Status automático.** Ao atingir o limite, o operador passa a **Ocupado**; ao ser liberado de algum equipamento, volta a **Ativo**.
- **Quem pode ser responsável.** Apenas operadores com status **Ativo** e do **mesmo setor** do equipamento.
- **Equipamento inativo ou em manutenção** não possui operador vinculado.
- **Restrições para o operador.** Só é possível trocar de setor, ficar Inativo/Bloqueado ou ser desativado se ele não tiver equipamentos sob sua responsabilidade. Também não é possível reduzir o nível abaixo da quantidade de equipamentos que ele já opera.
- **Desativar** remove o registro de forma definitiva e pede confirmação (`Y/N`).

### Atualizar cadastro (opção 3)

| Alvo | Opções disponíveis |
|------|--------------------|
| Equipamento (busca pelo ID, ex.: `A07`) | Estado operacional, operador responsável, setor associado, nível de prioridade, desativar |
| Operador (busca pelo ID, ex.: `1003`) | Setor associado, status, quantidade de operações, nível operacional, desativar |

### Consultar registro (opção 4)

1. Status de um operador, buscando por **nome** ou **ID**
2. Estado operacional de um equipamento
3. Operadores disponíveis para operar equipamentos em um setor

### Relatórios operacionais (opção 5)

1. Todos os operadores e suas informações
2. ID, nome e status dos operadores de um setor
3. Todos os equipamentos de um setor
4. Operadores e equipamentos de um setor (relatório integrado)
5. Operador mais ativo de um setor (maior número de operações realizadas)

## Dados de teste

O arquivo `vetor_teste_operario.c` contém um vetor `cad_op[50]` com 49 operadores já registrados (o operador 1006 está com `registrado = 0`), distribuídos em vários setores, níveis e status. Ele **não é um programa independente**: serve para substituir o cadastro manual durante os testes.

Para usá-lo, em `main` de `central_cadastro_func.c`:

1. Substitua a declaração `cadastro_operador cad_op[LEN_OP];` pelo conteúdo de `vetor_teste_operario.c`.
2. Remova o laço que inicializa `id_operador` e `registrado` logo no início da `main`, pois ele sobrescreveria os dados do vetor.
3. Inicialize o contador com `int cont_op = 49;`.

Ordem dos campos de cada linha do vetor:

```
{ id, nome, setor, nivel, status, operacoes, equips, registrado }
```

> O campo `equips` já vem preenchido, mas nenhum equipamento é cadastrado junto com o vetor. Para testar transferências de equipamentos, cadastre os equipamentos manualmente.

## Limitações

- Os dados ficam **apenas em memória**: ao encerrar o programa, todos os registros são perdidos.
- Capacidade fixa: 50 operadores e 150 equipamentos.

## Licença

Distribuído sob a licença [MIT](LICENSE). © 2026 KaikyBizon.
