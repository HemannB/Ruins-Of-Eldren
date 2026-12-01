# Ruins of Eldren

**Ruins of Eldren** é uma demo de RPG em primeira pessoa desenvolvida na
disciplina de **Computação Gráfica**, utilizando C++17 e OpenGL. O projeto
aplica os conceitos básicos aprendidos em aula à construção de um jogo
inspirado em **The Elder Scrolls: Arena**.

A proposta combina um cenário tridimensional com personagens e armas em
sprites, exploração de uma floresta noturna e combate corpo a corpo. A
renderização utiliza o pipeline fixo do OpenGL, permitindo trabalhar
diretamente com primitivas, transformações, projeções, texturas e iluminação.

## Estado atual

A versão atual é uma **demo jogável**: o jogador começa com os punhos,
encontra um NPC que entrega uma caixa com uma espada e segue pela trilha
até o chefe diante do castelo.

- Movimentação em primeira pessoa com teclado e mouse, corrida e stamina.
- Combate com socos alternados e espada, com dano sincronizado à animação.
- Três goblins com estados de espera, perseguição, ataque e morte.
- NPC animado, interação com a caixa e seleção de equipamento.
- Colisões do jogador com árvores, personagens, caixa e castelo.
- Floresta que se repete ao redor do jogador, céu noturno, lua, estrelas,
  nuvens, iluminação, névoa e partículas.
- Interface com barras de vida e stamina, vida dos inimigos e inventário
  textual: punhos no espaço 1, espada no espaço 2 e espaço 3 reservado.
- Chefe com 280 pontos de vida protegendo a chegada ao castelo.
- Morte do jogador ao zerar a vida, com tela de derrota e reinício da partida.

Ao derrotar o chefe, a partida é encerrada em uma tela preta com **DEMO**.
Pressione `R` para reiniciar ou `Esc` para sair. O castelo compõe o cenário;
seu interior ainda não faz parte da demo.

Se a vida do jogador chegar a zero, a partida para e aparece **VOCE MORREU**.
Movimento, ataques, troca de equipamento e interações ficam bloqueados.
Use `R` para recomeçar com vida e stamina completas e a cena restaurada,
ou `Esc` para sair.

## Conceitos de Computação Gráfica aplicados

| Conceito | Aplicação no jogo |
|---|---|
| Primitivas geométricas | Construção do chão, da trilha, dos planos dos sprites e dos elementos da interface |
| Transformações geométricas | Translação, rotação e posicionamento dos elementos no mundo |
| Projeção em perspectiva | Visualização do cenário tridimensional pela câmera em primeira pessoa |
| Câmera e coordenadas | Controle da direção do olhar e do movimento com teclado e mouse |
| Mapeamento de texturas | Aplicação de imagens ao terreno, às árvores, ao céu e aos personagens |
| Billboards e animação | Personagens em planos voltados para a câmera e animações por quadros de spritesheets |
| Profundidade e transparência | Uso do buffer de profundidade, teste de alfa e mistura de cores para compor a cena |
| Iluminação e atmosfera | Luz direcional da lua, iluminação ambiente, névoa por distância e partículas |
| Projeção ortográfica | Desenho das armas e da interface 2D sobre o cenário 3D |

Além da renderização, o projeto utiliza cálculos de distância e direção,
testes de colisão no plano X/Z e máquinas de estados para as interações e o
comportamento dos personagens.

## Tecnologias

- **C++17** para a lógica e a organização do jogo.
- **OpenGL Legacy** para a renderização com pipeline fixo.
- **GLFW**, **GLEW** e **GLU** para janela, entrada, acesso às funções do
  OpenGL e configuração da câmera e das projeções.
- **stb_image** para carregar as imagens dos assets.
- **CMake** e **CTest** para compilar o projeto e executar os testes.

## Como executar

### Dependências no Linux Mint / Ubuntu

```bash
sudo apt update
sudo apt install -y build-essential cmake pkg-config \
    libgl1-mesa-dev libglu1-mesa-dev libglew-dev libglfw3-dev
```

### Compilar e jogar

Na raiz do repositório, execute:

```bash
./run.sh
```

O script compila o jogo em modo Release e inicia a aplicação. Também é
possível compilar e executar manualmente:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/ruins_of_eldren
```

## Controles

| Entrada | Ação |
|---|---|
| `W`, `A`, `S`, `D` | Caminhar |
| Mouse | Olhar ao redor |
| `Shift esquerdo` + movimento | Correr, consumindo stamina |
| Botão esquerdo do mouse | Socar ou atacar com a espada |
| `E`, perto da caixa | Abrir a caixa do NPC e receber a espada |
| `1` | Equipar os punhos |
| `2` | Equipar a espada, depois de obtê-la |
| `R` | Reiniciar a demo |
| `Esc` | Sair |

Os ataques também consomem stamina. Para obter a espada, aproxime-se do NPC,
aguarde a entrega da caixa e pressione `E` perto dela. Depois, use `2` para
equipar a arma.

## Organização do projeto

| Caminho | Responsabilidade |
|---|---|
| [`src/Application.cpp`](src/Application.cpp) | Janela, entrada e ciclo principal do jogo |
| [`src/Scene.cpp`](src/Scene.cpp) | Integração dos sistemas e renderização da cena |
| [`src/Camera.cpp`](src/Camera.cpp) e [`src/Player.cpp`](src/Player.cpp) | Câmera, movimentação, vida e stamina |
| [`src/Gameplay.cpp`](src/Gameplay.cpp) | Inimigos, NPC, dano, colisões, interação e fim da demo |
| [`src/Actors.cpp`](src/Actors.cpp) | Renderização dos personagens e do castelo |
| [`src/Weapon.cpp`](src/Weapon.cpp) | Animações dos punhos e da espada e momento do impacto |
| [`src/World.cpp`](src/World.cpp) | Terreno, trilha, árvores e suas colisões |
| [`src/Sky.cpp`](src/Sky.cpp) e [`src/Atmosphere.cpp`](src/Atmosphere.cpp) | Céu, iluminação, névoa e partículas |
| [`src/Hud.cpp`](src/Hud.cpp) | Barras, inventário, aviso de interação e tela final |
| [`src/Texture.cpp`](src/Texture.cpp) e [`src/SpriteAtlas.cpp`](src/SpriteAtlas.cpp) | Carregamento de texturas e seleção dos quadros das animações |
| [`include/`](include/) | Cabeçalhos e configurações |
| [`assets/`](assets/) | Texturas do cenário e sprites dos personagens e das armas |
| [`tests/`](tests/) | Testes de lógica e dos hooks de extensão |
| [`third_party/`](third_party/) | Biblioteca de carregamento de imagens |

Os parâmetros de câmera, movimento, atmosfera, castelo e chefe ficam em
[`include/Config.hpp`](include/Config.hpp).

## Testes

Para executar os testes existentes com as assertions habilitadas, utilize
uma compilação Debug:

```bash
cmake -S . -B build-tests -DCMAKE_BUILD_TYPE=Debug
cmake --build build-tests --parallel
ctest --test-dir build-tests --output-on-failure
```

O teste `gameplay` verifica interações, obtenção da espada, combate,
colisões, reinicialização, chefe e encerramento da demo. O teste `player_death`
verifica dano fatal, bloqueio de ações após a morte e reinício completo.
O teste `weak_hooks` verifica a substituição dos hooks de extensão no Linux
com GCC ou Clang.
Os testes automatizados verificam a lógica; a apresentação visual e os
controles podem ser conferidos executando o jogo.
