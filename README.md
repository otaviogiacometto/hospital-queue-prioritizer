# 🏥 Priorização de Atendimento Hospitalar

Segundo Exercício-Programa (EP2) da disciplina **ACH2002 – Introdução à Análise de Algoritmos**  
Escola de Artes, Ciências e Humanidades – EACH/USP | 2º Semestre de 2025

---

## 📖 Sobre o Projeto

Programa em C que simula a organização de uma fila de triagem hospitalar. A partir de um arquivo `.csv` contendo pacientes com suas prioridades, categorias e tempo de espera, o programa:

1. **Reclassifica** pacientes que esperaram além do tempo seguro para sua condição (escalonamento)
2. **Ordena** a fila com base em múltiplos critérios de prioridade
3. **Gera** um novo arquivo CSV com a ordem final de atendimento

---

## 🚀 Como Compilar e Executar

```bash
gcc 17017390.c -o EP2
./EP2 pacientes.csv
```

O programa gera automaticamente o arquivo `OrdemDeAtendimentos.csv` com a fila ordenada.

---

## 📥 Formato de Entrada

Arquivo `.csv` com uma linha por paciente, contendo três campos separados por vírgula:

| Campo | Valores possíveis |
|---|---|
| Cor de triagem | `Vermelho`, `Laranja`, `Amarelo`, `Verde`, `Azul` |
| Categoria preferencial | `Idoso`, `PCD`, `Gravida`, `Pessoa Obesa`, `Recem Nascido`, `N/A` |
| Tempo de espera (min) | Inteiro |

**Exemplo:**
```
Amarelo,N/A,30
Verde,Idoso,10
Laranja,N/A,11
```

---

## ⚙️ Regras de Processamento

### 1. Escalonamento de Prioridade

Se um paciente exceder o tempo limite para sua cor, sobe um nível de gravidade:

| Cor atual | Tempo limite | Nova cor |
|---|---|---|
| Laranja | > 10 min | Vermelho |
| Amarelo | > 60 min | Laranja |
| Verde | > 120 min | Amarelo |
| Azul | > 240 min | Verde |

> O escalonamento ocorre apenas uma vez por paciente.

### 2. Ordenação da Fila (múltiplos critérios)

- **Critério 1 — Gravidade:** Vermelho > Laranja > Amarelo > Verde > Azul
- **Critério 2 — Vermelho/Laranja:** desempate por maior tempo de espera (categoria ignorada)
- **Critério 3 — Amarelo/Verde/Azul:**
  - Pacientes com atendimento preferencial (Idoso, PCD, etc.) antes de `N/A`
  - Empate resolvido por maior tempo de espera

---

## 📤 Formato de Saída

Arquivo `OrdemDeAtendimentos.csv` com o mesmo formato da entrada, na ordem final de atendimento.

**Exemplo:**
```
Vermelho,N/A,12
Vermelho,N/A,5
Laranja,N/A,70
Amarelo,PCD,35
Amarelo,N/A,30
Verde,Idoso,10
```

---

## 🗂️ Estrutura do Repositório

```
.
├── 17017390.c                # Código-fonte principal
└── README.md
```

---

## 👤 Autor

**Otávio Martins**  
Número USP: 17017390  
EACH – Universidade de São Paulo
