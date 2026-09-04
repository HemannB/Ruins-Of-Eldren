# Ruins of Eldren

`Ruins of Eldren` e um RPG 3D curto, inspirado nos primeiros jogos da serie
The Elder Scrolls. O projeto sera desenvolvido como trabalho da disciplina de
Computacao Grafica, usando C++17 e o pipeline fixo do OpenGL.

## Recorte jogavel

O primeiro objetivo e produzir uma unica missao completa:

1. conversar com um morador na vila;
2. atravessar um caminho ate uma ruina;
3. enfrentar um pequeno grupo de inimigos;
4. derrotar o chefe e recuperar um artefato;
5. devolver o artefato ao morador.

O mapa tera somente quatro areas conectadas: vila, caminho, ruina e sala do
chefe. O jogador tera uma espada, pontos de vida e um item de cura. Nao fazem
parte desse recorte inventario complexo, niveis, arvore de habilidades,
crafting, mundo aberto ou missoes secundarias.

## Desenvolvimento incremental

Cada etapa deve terminar com o jogo compilando e executando antes de virar um
commit:

1. abrir uma janela e manter o loop principal;
2. desenhar uma cena 3D de teste;
3. controlar uma camera em primeira pessoa;
4. construir o mapa com primitivas low-poly;
5. impedir que o jogador atravesse o cenario;
6. adicionar vida, dano e cura;
7. adicionar a espada e o ataque;
8. implementar um inimigo com estados parado, perseguindo e atacando;
9. adicionar dialogo e estados da missao;
10. adicionar chefe, artefato e condicao de vitoria;
11. aplicar iluminacao, nevoa e acabamento visual;
12. corrigir problemas e preparar a apresentacao.

As mecanicas serao mantidas simples. Novos sistemas so entram depois que a
etapa anterior estiver funcionando.

## Dependencias

- compilador com suporte a C++17;
- OpenGL;
- GLEW;
- GLFW;
- GLU.

## Compilacao

Na raiz do repositorio, execute:

```bash
cmake -S RuinsOfEldren -B build/RuinsOfEldren
cmake --build build/RuinsOfEldren
./build/RuinsOfEldren/ruins_of_eldren
```

Use `W`, `A`, `S` e `D` para mover o cubo. Pressione `Esc` para fechar a
janela.

As texturas de grama e terra ficam em `assets/textures` e sao repetidas sobre
o terreno para evitar esticar uma unica imagem por todo o mapa.

As arvores usam billboards: cada arvore e um plano com transparencia que gira
no eixo vertical para permanecer voltado para a camera.

## Convencoes de codigo

- nomes de tipos em `PascalCase`;
- funcoes e variaveis em `camelCase`;
- constantes em `kPascalCase`;
- estado encapsulado em tipos pequenos, evitando variaveis globais;
- recursos liberados pelo mesmo objeto que os adquiriu;
- cabecalhos contendo declaracoes e arquivos `.cpp` contendo implementacoes;
- um commit por mudanca funcional, sem misturar refatoracao e funcionalidade.
