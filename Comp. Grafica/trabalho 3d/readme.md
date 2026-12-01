# Jogo 3D — Ataque de Barris

## Como jogar

Você controla um personagem armado no fundo de uma arena. Barris rolam em sua direção vindos do topo — destrua o máximo que conseguir antes que eles te alcancem. Alguns barris têm inimigos em cima que também atiram em você. Boa sorte!

---

## Controles principais

### Movimentação

| Tecla | Ação |
|---|---|
| **W** | Andar para frente |
| **S** | Andar para trás |
| **A** | Girar para a esquerda |
| **D** | Girar para a direita |
| **Q** | Andar de lado para a esquerda |
| **E** | Andar de lado para a direita |
| **Barra de espaço** | Atirar |

### Mira

| Ação | Efeito |
|---|---|
| **Mover o mouse** | A arma acompanha o mouse (para cima, baixo, esquerda, direita) |
| **Clique esquerdo** | Atirar |

> A arma tem um limite de movimento de 60° para cada lado — como se você estivesse mirando dentro de um cone. Não dá para virar a arma para trás.

---

## Câmeras

O jogo tem **três visões** diferentes. Troque a qualquer momento:

| Tecla | Visão | O que você vê |
|---|---|---|
| **1** | Primeira pessoa | Você vê pelos olhos do personagem, olhando para frente |
| **2** | Na arma | Você vê pelo cano da arma, como uma mira de verdade. Aparece parte do cano na tela |
| **3** | Terceira pessoa | A câmera fica atrás e acima do personagem, mostrando o corpo inteiro |
| **TAB** | Troca | Troca para outras cameras extras |

### Controlando a câmera 3 (terceira pessoa)

| Ação | Efeito |
|---|---|
| **Segurar botão direito do mouse + arrastar** | Gira a câmera em volta do personagem (360°) |
| **Arrastar para cima/baixo** | Sobe ou desce o ângulo da câmera |
| **Tecla +** | Aproxima a câmera (zoom in) |
| **Tecla -** | Afasta a câmera (zoom out) |

> Nas câmeras 1 e 2, o mouse **só** controla a arma. Na câmera 3, o mouse **também** gira a câmera em volta do personagem — mas apenas quando você segura o botão direito.

---

## Iluminação e ambiente

| Tecla | Efeito |
|---|---|
| **5** | Iluminação padrão do jogo (luz principal + preenchimento) |
| **6** | Iluminação de estúdio (três pontos de luz, como num ensaio fotográfico) |
| **7** | Iluminação de sol (luz dura, sombras fortes) |
| **N** | Liga/desliga o **modo noturno** — todas as luzes da arena apagam e a lanterna da sua arma vira a única fonte de luz |
| **F** | Liga/desliga a lanterna da arma manualmente (independente do modo noturno) |

> O **modo noturno** é uma das funcionalidades principais. Aperte **N** e veja a arena ficar escura, iluminada apenas pelo cone de luz que sai da sua arma. Mova o mouse para ver o feixe acompanhar a mira.

---

## Pausa e reinício

| Tecla | Efeito |
|---|---|
| **P** | Pausa os barris e os tiros inimigos. Você pode continuar se movendo e atirando |
| **R** | Reinicia o jogo do zero (zera pontos, vida e barris) |

> A pausa é útil quando você quiser **demonstrar** o jogo sem que os barris atrapalhem. Você continua livre para mirar, atirar e mostrar as funcionalidades.

---

## Debug e demonstração

| Tecla | Efeito |
|---|---|
| **V** | Liga/desliga os **modos de debug** — mostra a área de colisão dos personagens (cilindros verdes) e as luzes da cena (marcadores coloridos) |
| **C** ou **Tab** | Troca para a próxima câmera em sequência (atalho alternativo ao 1/2/3) |

> O modo debug é útil para **explicar** como o jogo funciona: você vê exatamente onde cada personagem colide, e de onde cada luz está iluminando.

---

## Objetivo

- **Destruir barris**: cada barril aguenta vários tiros. Quando a vida dele chega a zero, ele é destruído e você ganha pontos.
- **Sobreviver**: se um barril encostar em você, ou se um tiro de inimigo te acertar, você perde uma vida.
- **Ganhar**: destrua a quantidade de barris necessária (definida nas configurações) antes de perder todas as vidas.
- **Perder**: se sua vida chegar a zero, é game over.

O placar no topo da tela mostra:
- **Vidas**: quantas você ainda tem
- **Pontos**: quantos tiros acertaram barris/inimigos
- **Faltam**: quantos barris ainda precisa destruir para vencer

---

## Mini mapa

No **canto inferior direito** da tela fica o mini mapa da arena, visto de cima:

- **Contorno branco**: os limites da arena
- **Círculo verde com seta**: você (a seta mostra para onde você está olhando)
- **Círculos laranja**: barris rolando
- **Círculos vermelhos menores**: inimigos em cima dos barris

O fundo do mini mapa é transparente — você continua vendo o jogo por trás dele.

---

## Requisitos

- Sistema operacional com **OpenGL** e **FreeGLUT** instalados.
- Arquivo `configuracoes.xml` no mesmo diretório do executável (permite ajustar velocidade, tamanho da arena, vidas, etc.).

Bom jogo! 🎯