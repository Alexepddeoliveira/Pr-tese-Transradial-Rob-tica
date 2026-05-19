# Protótipo de Prótese Transradial Robótica de Baixo Custo

Este repositório contém o código-fonte, esquemas de hardware e documentação para a replicação de uma prótese transradial robótica de código aberto. O objetivo principal deste projeto é democratizar o acesso a tecnologias assistivas, oferecendo uma alternativa viável, barata e facilmente replicável para pessoas que não possuem acesso a próteses comerciais de alto custo.

## 👥 Desenvolvedores
* **[Alex Oliveira]** — Co-criador do Hardware e Desenvolvedor de Software.
* **[Erik Marcio]** — Co-criador do Hardware e Desenvolvedor de Software.

## ⚙️ Como o Projeto Funciona

O sistema utiliza uma abordagem mecânica baseada em cabos de tração para simular os tendões biológicos da mão humana:
* **Fechamento (Preensão):** Motores DC (Motores de carrinho de controle remoto) acoplados a caixas de redução tracionam fios de nylon instalados no interior dos dedos impressos em 3D.
* **Abertura (Extensão):** Elásticos convencionais posicionados na região posterior (dorso) dos dedos aplicam a força de retorno necessária para abrir a mão assim que os fios de nylon são afrouxados pelos motores.

### Componentes de Hardware Utilizados
* Microcontrolador Arduino Uno.
* Placa de Controle de Motores (Shield HW-130 V0.0.3 baseado no registrador 74HC595).
* Estrutura da mão impressa em filamento PLA
* Componentes mecânicos Lego Technic para a estrutura do antebraço. furamente substituidos por modelos impressos em 3d
* Fios de Nylon e Elásticos comuns.

---

## 🛠️ Engenharia Reversa e Mapeamento de Bits (Shield HW-130)

Como esta revisão específica da placa possui um endereçamento de pinos fora do padrão comercial, o mapeamento exato de bytes para o acionamento das Pontes H foi decifrado por engenharia reversa sucessiva. Os registradores operam sob a seguinte configuração:

| Comando Serial | Atuação Mecânica | Byte Enviado (Hex) | Estado Binário do Registrador |
| :--- | :--- | :--- | :--- |
| **`Q`** / **`q`** | Motor 2 - Movimento Normal (Direita) | `0x02` | `0000 0010` |
| **`Z`** / **`z`** | Motor 2 - Movimento Invertido (Esquerda) | `0x20` | `0010 0000` |
| **`A`** / **`a`** | Motor 2 - Frenagem/Parada Completa | `0x00` | `0000 0000` |
| **`W`** / **`w`** | Motor 3 - Movimento Normal (Direita) | `0xC0` | `1100 0000` |
| **`X`** / **`x`** | Motor 3 - Movimento Invertido (Esquerda) | `0x20` | `0010 0000` |
| **`S`** / **`s`** | Motor 3 - Frenagem/Parada Completa | `0x00` | `0000 0000` |

---

## 📂 Organização do Repositório

* 📂 `/src`: Contém o código `.ino`.
* 📂 `/hardware`: Espaço reservado para esquemas elétricos ou pinagem.
* 📂 `/3d-models`: arquivos STL.
* 📂 `/docs`: artigo acadêmico.
