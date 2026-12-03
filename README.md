# Sistema de Doação de Órgãos

Trabalho prático da disciplina de **Programação e Algoritmos**, do curso de Ciência da Computação da Universidade Estadual do Ceará (UECE).

**Equipe** — Ulisses Alves, Mateus Sabino, Vinicius Nepomuceno e Enzo Gabriel

**Professora** — Ana Luiza Bessa de P. Barros

O sistema é uma simulação acadêmica em C11, com interface de terminal e persistência em arquivos de texto. Ele gerencia cadastros de doadores e receptores, organiza as filas por órgão e prioridade, registra doações e gera relatórios a partir dos dados armazenados. As regras de compatibilidade pertencem à simulação do trabalho.

[Enunciado do trabalho em PDF](SistemaDeDoacaoDeOrgaos_UlissesAlves_MateusSabino_ViniciusNepomuceno_EnzoGabriel.pdf)

## Estrutura de pastas

```text
.
├── fontes/                     # Implementação em C
│   ├── main.c
│   ├── painel.c
│   ├── funcoes_acesso.c
│   ├── funcoes_usuarios.c
│   ├── filtros.c
│   ├── Funcao_filas.c
│   ├── doacoes.c
│   ├── fila_doacoes.c
│   └── relatorios.c
├── headers/                    # Cabeçalhos dos módulos
│   ├── painel.h
│   ├── funcoes_acesso.h
│   ├── funcoes_usuarios.h
│   ├── filtros.h
│   ├── Funcao_filas.h
│   ├── doacoes.h
│   ├── fila_doacoes.h
│   └── relatorios.h
├── dados/                      # Arquivos de dados usados pelo programa
│   ├── acesso_administradores.txt
│   ├── acesso_usuarios.txt
│   ├── dados_doadores.txt
│   ├── dados_pacientes.txt
│   ├── doacoes.txt
│   ├── relatorios.txt
│   └── salvar_filas.txt
├── .idea/                      # Configurações do CLion
├── .vscode/                    # Configurações do Visual Studio Code
├── CMakeLists.txt              # Configuração da compilação
├── README.md
├── Relatorio                   # Relatório do trabalho em PDF
└── SistemaDeDoacaoDeOrgaos_UlissesAlves_MateusSabino_ViniciusNepomuceno_EnzoGabriel.pdf
```

## Contribuições da equipe

A divisão de tarefas consta na seção 6 do [relatório do trabalho](Relatorio).

| Integrante | Contribuições |
| --- | --- |
| **Ulisses Alves** | Desenvolveu as funções de login e autenticação, o painel de acesso, os menus do sistema e funções de gerenciamento de doadores. |
| **Enzo Gabriel** | Implementou funções relacionadas aos doadores, os filtros de pesquisa e os relatórios estatísticos. |
| **Vinicius Nepomuceno** | Desenvolveu as funções de doação, incluindo a verificação de compatibilidade, o registro das operações e o histórico de doações. |
| **Mateus Sabino** | Desenvolveu as funções de fila, incluindo a organização dos receptores, o gerenciamento das filas e a ordenação por prioridade. |

## Compilar e executar

Em um terminal, abra a raiz do repositório. Use um compilador C com suporte a C11 e, para a primeira opção, CMake 3.20 ou superior.

**Com CMake**

```bash
cmake -S . -B build
cmake --build build
./build/Trabalho_PA
```

**Diretamente com GCC**

```bash
gcc -std=c11 -Iheaders fontes/*.c -o Trabalho_PA
./Trabalho_PA
```

Execute o binário a partir da **raiz do repositório**, pois o programa abre os arquivos por caminhos relativos ao diretório `dados/`.

No menu inicial, escolha **Administrador** ou **Paciente**. Para entrar como administrador, use um par de ID e senha numérica configurado em `dados/acesso_administradores.txt`. O acesso do paciente é criado no cadastro. A senha inicial corresponde à idade informada no momento do cadastro e fica gravada separadamente em `dados/acesso_usuarios.txt`. Doadores são gerenciados pelo administrador.

## Funcionalidades

| Painel administrativo | Operações |
| --- | --- |
| **Cadastro** | Adicionar, editar e excluir pacientes e doadores. A exclusão é bloqueada quando o cadastro está vinculado a uma doação no histórico. |
| **Busca** | Escolher **Pacientes** ou **Doadores** e buscar por **ID**, **tipo sanguíneo**, **nome** ou **disponibilidade**. Cada seção consulta o arquivo do grupo escolhido. |
| **Doações** | Consultar a compatibilidade sanguínea de um par, registrar a doação pelos IDs do doador e do paciente e consultar o histórico. |
| **Lista** | Visualizar a fila por órgão, listar todas as filas ou consultar a posição de um paciente pelo ID. |
| **Relatórios** | Gerar todos os relatórios ou executar cada consulta separadamente. |

No painel do paciente, **Minha posição** mostra o órgão, a prioridade e a posição na fila. **Meus dados** consulta o cadastro associado ao ID de acesso.

### Como funcionam as buscas

| Opção | Comportamento |
| --- | --- |
| **ID** | Procura o código exato e exibe os dados do cadastro encontrado. |
| **Tipo sanguíneo** | Valida o formato ABO/Rh e exibe todos os registros com o tipo informado. Por exemplo, `a+` encontra `A+`. |
| **Nome** | Aceita o nome completo ou um trecho, sem distinguir maiúsculas de minúsculas. Por exemplo, `silva` encontra `Ana Silva`. |
| **Disponibilidade** | Filtra pelos valores `Disponivel` ou `Indisponivel`, sem distinguir maiúsculas de minúsculas. |

Os filtros percorrem sequencialmente o arquivo selecionado. As buscas textuais compartilham a leitura dos registros em `filtros.c`. A consulta por ID reaproveita as rotinas de cadastro em `funcoes_usuarios.c`.

### Exemplo de uso

1. No **Painel Cadastro**, cadastre um doador fictício e um paciente fictício com órgão `RIM`, tipo sanguíneo `A+` e disponibilidade `Disponivel`. Anote os IDs.
2. No **Painel Busca**, procure o doador pelo nome em **Doadores** e o paciente pelo ID em **Pacientes**. No **Painel Lista**, consulte a posição do paciente na fila de rim.
3. No **Painel Doações**, consulte a compatibilidade sanguínea e registre a doação pelos dois IDs. Abra o histórico para conferir o registro.
4. Volte ao **Painel Busca** e filtre por `Indisponivel` em cada grupo para conferir a situação dos dois cadastros.

## Modelagem e estruturas de dados

| Tipo em C | Representação |
| --- | --- |
| `struct paciente` | Guarda ID, nome, idade, peso, altura, tipo sanguíneo, prioridade, órgão necessário e disponibilidade. Em memória, `tipo_orgao` identifica a fila e `prox` aponta para o próximo paciente. |
| `struct dados_doador` | Guarda ID, nome, idade, peso, altura, tipo sanguíneo, órgão oferecido, disponibilidade e o campo `prioridade`. O campo do órgão se chama `orgao_necessario` no código. A ordenação das filas usa a prioridade dos pacientes. |
| `struct doacao` | Guarda ID da doação, IDs do doador e do paciente, órgão doado e data em `time_t`. Inclui `tipo_orgao`, `ordem_chegada` e `prox` para a estrutura de fila de doações. |
| `TipoOrgao` | Enumeração que indexa as filas em um vetor. Os índices são `0` coração, `1` rim, `2` fígado, `3` pulmão e `4` córnea. `TOTAL_ORGAOS` define o tamanho do vetor. |
| `ResultadoDoacao` | Enumeração que representa sucesso ou o motivo da recusa, como incompatibilidade, indisponibilidade ou registro já existente. |

A doação referencia os cadastros pelos IDs. A verificação de ID duplicado ocorre dentro do arquivo de cada grupo, portanto um paciente e um doador podem ter o mesmo número.

```mermaid
erDiagram
    DOADOR ||--o{ DOACAO : "participa"
    PACIENTE ||--o{ DOACAO : "recebe"
```

### Filas e ordenação

- **Filas de pacientes.** Um vetor com `TOTAL_ORGAOS` posições guarda o ponteiro para o primeiro nó de cada lista simplesmente encadeada. Uma fila vazia tem cabeça `NULL`.
- **Inserção por prioridade.** Ao ler os cadastros, `carregar_filas` converte o nome do órgão no índice da fila, aloca um nó e chama `inserir_ordenado`. Valores maiores de prioridade ficam no início. Em caso de empate, o novo nó entra depois daqueles com a mesma prioridade, preservando a ordem de leitura do arquivo.
- **Consulta de posição.** `pesquisar_posicao` percorre as filas e conta os nós a partir de 1 em cada órgão até encontrar o ID. A fila é reconstruída a partir dos cadastros e inclui registros com status `Indisponivel`.
- **Histórico de doações.** O painel lê o arquivo na ordem em que as doações foram gravadas. `carregar_historico_doacoes` monta um vetor dinâmico de registros com `realloc`. O painel libera o vetor depois de exibi-lo.

A inserção ordenada percorre até `m` nós de uma fila com `m` pacientes. Considerando apenas o encadeamento, reconstruir as filas pode chegar a `O(n²)` quando os `n` pacientes pertencem ao mesmo órgão. A consulta de posição e a busca em arquivo fazem, no pior caso, uma passagem linear pelos registros.

## Implementação

### Registro de uma doação

1. O administrador seleciona um doador e um paciente por ID.
2. `realizar_doacao` verifica a disponibilidade dos envolvidos, a compatibilidade ABO/Rh e a correspondência entre o órgão oferecido e o solicitado.
3. O histórico é consultado para impedir uma nova doação com o mesmo ID de doador e órgão. O ID da nova doação é gerado somando 1 ao maior ID já registrado.
4. O programa grava o ID da doação, os IDs dos envolvidos, o órgão e o horário. Em seguida, atualiza os dois cadastros para `Indisponivel`.

O módulo também implementa `encontrar_paciente_compativel`, que percorre as filas por prioridade e escolhe o primeiro paciente disponível com órgão e tipo sanguíneo compatíveis. No menu de doações, o administrador informa o ID do receptor manualmente.

### Persistência

| Arquivo | Uso |
| --- | --- |
| `dados/dados_doadores.txt` | Cadastros dos doadores. |
| `dados/dados_pacientes.txt` | Cadastros dos pacientes e fonte para reconstrução das filas. |
| `dados/acesso_administradores.txt` | IDs e senhas numéricas dos administradores. |
| `dados/acesso_usuarios.txt` | IDs e senhas numéricas dos pacientes. |
| `dados/doacoes.txt` | Histórico das doações, com uma linha por registro. |
| `dados/salvar_filas.txt` | Exportação das filas em linhas separadas por vírgula. |
| `dados/relatorios.txt` | Relatórios gerados pelo painel, acrescentados ao conteúdo existente. |

Os arquivos de cadastro armazenam nove linhas por registro. A primeira tem o formato `ID: <codigo>` e é seguida, em ordem, por nome, idade, peso, altura, tipo sanguíneo, prioridade, órgão e disponibilidade. Os valores esperados para os órgãos das filas são `CORACAO`, `RIM`, `FIGADO`, `PULMAO` e `CORNEA`.

Cadastros novos são acrescentados ao arquivo. Edições e exclusões reescrevem os registros em um arquivo temporário e substituem o original. O histórico continua referenciando os mesmos IDs após a edição dos cadastros. O formato de cada linha de doação é `id_doacao;id_doador;id_paciente;orgao;timestamp`.

### Relatórios

- Médias de idade, peso e altura, calculadas separadamente para doadores e pacientes.
- Quantidade de doadores por órgão.
- Tabela de receptores agrupados por órgão e tipo sanguíneo.
- Órgão mais solicitado nos cadastros de pacientes.
- Total de doações no histórico.
- Total de receptores aguardando, calculado a partir dos cadastros com status `Disponivel`.

### Organização do código

| Módulo | Responsabilidade |
| --- | --- |
| [`main.c`](fontes/main.c) | Ponto de entrada, carregamento inicial das filas e abertura do menu de acesso. |
| [`painel.c`](fontes/painel.c) | Menus, navegação e chamada das operações. |
| [`funcoes_acesso.c`](fontes/funcoes_acesso.c) | Autenticação de administradores e pacientes. |
| [`funcoes_usuarios.c`](fontes/funcoes_usuarios.c) | Cadastro, edição, exclusão e consultas por ID. |
| [`filtros.c`](fontes/filtros.c) | Busca por nome, tipo sanguíneo e disponibilidade. |
| [`Funcao_filas.c`](fontes/Funcao_filas.c) | Carregamento, ordenação, consulta e exportação das filas de pacientes. |
| [`doacoes.c`](fontes/doacoes.c) | Validação da doação, gravação e leitura do histórico. |
| [`fila_doacoes.c`](fontes/fila_doacoes.c) | Rotina de inserção de doações no fim de uma fila por órgão, em ordem de chegada. |
| [`relatorios.c`](fontes/relatorios.c) | Geração das estatísticas em terminal e arquivo. |

As definições e interfaces dos módulos ficam em [`headers/`](headers/). O [`CMakeLists.txt`](CMakeLists.txt) define o executável `Trabalho_PA` e as fontes usadas na compilação.

### Pontos de integração pendentes

- O Painel Busca oferece quatro critérios. O filtro por órgão previsto no enunciado ainda falta para pacientes e doadores. O Painel Lista exibe as filas de pacientes por órgão. Uma listagem dedicada de doadores ainda está pendente.
- As rotinas de ordenação de pacientes por nome e código usam *bubble sort* em um vetor de até 100 cadastros. Essas rotinas e a fila de doações por ordem de chegada estão implementadas no código e ainda precisam ser ligadas aos menus. O histórico exibido usa a ordem do arquivo de doações.
- A opção **Informações na fila**, no painel do paciente, carrega as filas e ainda precisa exibir seus dados. A opção **Minha posição** já apresenta a posição do paciente.
- Quando o doador está `Disponivel`, alguns valores inválidos no campo de disponibilidade do paciente passam pela verificação. A situação do paciente precisa de validação explícita antes do registro.
