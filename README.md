# Ruins of Eldren: RPG de sprites em OpenGL Legacy

Projeto original **Ruins of Eldren** adaptado para um pequeno RPG em primeira pessoa, em C++17. A trilha, as arvores, o ceu e a camera foram mantidos. O esqueleto GLB, o antigo sistema de espada e o HUD antigo foram removidos. Os personagens agora sao billboards animados.

## Instalar e executar no Linux Mint

```bash
sudo apt update
sudo apt install -y build-essential cmake pkg-config \
    libgl1-mesa-dev libglu1-mesa-dev libglew-dev libglfw3-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
./build/ruins_of_eldren
```

Use esses comandos na raiz deste repositório. Também é possível compilar e
jogar com `./run.sh`, inclusive a partir de outro diretório.
Para executar os testes com as assertions habilitadas, use um build Debug:

```bash
cmake -S . -B build-tests -DCMAKE_BUILD_TYPE=Debug
cmake --build build-tests --parallel
ctest --test-dir build-tests --output-on-failure
```

## Controles

| Acao | Controle |
|---|---|
| Caminhar | WASD |
| Olhar | Mouse |
| Correr, consumindo stamina | Shift + WASD |
| Socar / golpear com espada | Botao esquerdo |
| Abrir a caixa do NPC e receber a espada | E (perto da caixa) |
| Equipar espada (depois de abrir a caixa) | 2 |
| Equipar punhos | 1 |
| Reiniciar cena | R |
| Sair | Esc |

O jogador **comeca com os punhos**. A espada esta dentro da caixa deixada
pelo NPC. Aproxime-se da caixa e pressione **E** para abrir: a espada entra
no espaco **2** do inventario. Pressione **2** para equipa-la e **1** para
voltar aos punhos. O espaco **3** permanece vazio. Os socos alternam entre
esquerda e direita; o dano ocorre no quadro de impacto e consome stamina.

## Mundo e personagens

- **Goblin 1:** aproximadamente `(-2, -28)`.
- **Goblin 2:** aproximadamente `(2, -39)`.
- **Goblin 3:** aproximadamente `(-2, -48)`.
- Cada goblin comeca em `Idle`, detecta o jogador a 6,5 unidades, persegue, ataca a 1,75 unidade e causa 10 de dano. Ao chegar a zero de vida, toca os nove quadros da morte uma unica vez e **permanece no ultimo quadro**; perde a barra de vida.
- Uma barra simples de HP acompanha cada inimigo vivo na tela.
- **NPC entregador:** aproximadamente `(7,-20)`, parado ao lado da trilha. A 6 unidades ele acena; a 2,5 unidades inicia a animacao de entrega, deixa o pacote e desaparece. A caixa permanece ate o jogador pressionar **E** a curta distancia e receber a espada.
- **Castelo:** billboard ilustrativo posicionado ao fim da trilha, perto de `z=-71`. **A transicao para o interior ainda nao faz parte desta versao**.

## Boss e fim da demo

O boss guarda a frente do castelo, em `kBossX` e `kBossZ` de `Config.hpp`.
Os goblins ficam distribuidos entre o NPC e a entrada do castelo. As posicoes
iniciais dos inimigos sao relativas ao castelo.

O boss usa os estados `Idle`, `Chase`, `Attack` e `Dead`, com 280 HP,
deteccao a 8 unidades e 18 de dano por ataque. Os GIFs fornecidos foram
convertidos em tres atlas de 3 por 3 quadros: `boss_idle.png`, `boss_move.png`
e `boss_attack.png`, preservando os tempos de 160, 120 e 110 ms.

Ao zerar a vida do boss, o jogo congela e mostra somente **DEMO** em uma
tela preta. **R** reinicia a partida; **Esc** fecha a janela.

## HUD

- Duas barras simples no canto inferior esquerdo: vida em vermelho e stamina em verde.
- Inimigos vivos mostram somente uma barra de vida, sem painel, nome ou nivel.
- Sem orbes, molduras, slots, icones ou texturas de interface.
- Inventario em texto: `1. PUNHOS`, `2. VAZIO`, `3. VAZIO`.
- Ao abrir a caixa, o segundo espaco passa a mostrar `2. ESPADA`.
- O equipamento ativo aparece destacado; perto da caixa aparece `E: ABRIR CAIXA`.

## Organizacao do codigo

| Arquivo | Responsabilidade |
|---|---|
| `src/Gameplay.cpp` | Estados da IA, dano, animacao de morte, NPC e pickups |
| `src/Actors.cpp` | Carregamento e renderizacao de sprites com billboards no 3D |
| `src/Weapon.cpp` | Viewmodel, idle de punhos e espada, socos alternados e timing de impacto |
| `src/Hud.cpp` | Barras de vida/stamina, inventario textual e aviso da caixa |
| `src/Scene.cpp` | Integracao de gameplay, renderizacao, barras dos inimigos e camera |
| `src/World.cpp` | Terreno e floresta repetidos, trilha e colisao das arvores |
| `src/Atmosphere.cpp` | Luz da lua, nevoa e particulas |
| `src/Texture.cpp`, `src/SpriteAtlas.cpp` | Texturas, UVs e quadros |
| `assets/sprites/` | Goblin, NPC, caixa, espada, castle, animacoes de punhos e espada |

Para ajustar tamanhos/posicoes, use `Hud.cpp`, `Actors.cpp` e `Weapon.cpp`. Para ajustar deteccao, dano e distancias, use `Gameplay.cpp`.

Os recursos de terreno, arvores e ceu do projeto original foram **intencionalmente mantidos**, pois fazem parte da trilha. O carregador GLB, a fonte antiga e as artes do HUD anterior foram removidos. A dependência `assimp` tambem foi removida do CMake.

## Colisao e posicao do castelo

O jogador e tratado como um ponto no plano X/Z. `World::collides` verifica
retangulos de 1 por 1 unidade nos troncos das arvores. `GamePlay::collides`
verifica inimigos vivos, NPC visivel, caixa no chao e castelo.
`Scene::movePlayer` guarda X/Z, tenta mover e restaura as duas coordenadas
se entrar em um retangulo. Corpos de goblins mortos nao bloqueiam a passagem;
itens coletados e NPC desaparecido deixam de bloquear.

Ajuste o castelo em `include/Config.hpp`: `kCastleX`, `kCastleY`, `kCastleZ`,
`kCastleWidth` e `kCastleHeight`. A posicao X/Z e a largura tambem alimentam
a colisao. A meia profundidade do obstaculo fica em `kCastleCollisionHalfDepth`.
O castelo e um plano fixo: nao gira para acompanhar a camera.
O terreno e as arvores se repetem em torno do jogador, sem limites de caminhada.
As coordenadas das texturas permanecem presas ao mundo para o chao nao deslizar.
A trilha termina na posicao Z do castelo.

## Noite e atmosfera

`Atmosphere` configura uma luz direcional da lua, iluminacao ambiente azulada,
nevoa por distancia e 160 particulas suaves que se deslocam lentamente.
O ceu e as barras da interface sao desenhados sem essa iluminacao e nevoa.
Ajustes em `include/Config.hpp`: `kMoonAmbient`, `kMoonDiffuse`, `kFogDensity`,
`kFogParticleCount` e `kFogParticleOpacity`. O terreno visivel e a floresta
usam uma area limitada ao redor da camera, mantendo o custo estavel ao caminhar.

## Verificacoes

- Compilacao C++17 com OpenGL, GLEW e GLFW: OK.
- Dois testes existentes aprovados em Debug: gameplay (incluindo boss e fim da demo) e substituição dos hooks.
- Integridade dos 24 PNGs e referências às imagens no código: OK.
- A janela, a renderização e a entrada por teclado/mouse podem ser conferidas com `./run.sh`; não foram executadas nesta revisão.
