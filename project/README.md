# Programming project

## Group elements

- up202506958 Francisco Manuel Souto Seixas
- up202504163 Afonso Castro Vieira de Abreu Herdeiro
- up202506957 Francisco Manuel de Vasconcelos Pais e Almiro Ferreira


## Accomplished tasks

Brief summary of what you implemented.

Começamos por conectar os computador ao repositório no GitHub svg-to-png.

SVGElements.hpp


//Ellipse
void translate(const Point &t) override;
Move o elemento. Para a elipse, basta mover o center — o radius não muda. O t tem o deslocamento em x e y.
void rotate(int angle, const Point &origin) override;
Roda o elemento. Para a elipse, as imagens dizem especificamente que só rodas o center em relação à origin — o radius não muda. É uma simplificação intencional do enunciado.
void scale(int factor, const Point &origin) override;
Escala o elemento. Para a elipse, escalas tanto o center como o radius em relação à origin.
SVGElement *clone() const override;
Cria uma cópia exata da elipse com new. Necessário para o <use> duplicar elementos. Devolve SVGElement* (ponteiro para a base) mas internamente cria um Ellipse.
protected:
Os membros fill, center e radius passam a ser acessíveis pelo Circle (subclasse), mas não por código externo. Se fossem private, o Circle não conseguia aceder.

//Polyline
std::vector<Point> points — lista de pontos que formam as linhas. Nas imagens, o atributo points é uma sequência de coordenadas XY
Color stroke — cor da linha
protected — porque Line e Polygon vão herdar e precisam de aceder a points e stroke
Tem draw próprio — desenha linhas entre pontos consecutivo

img  → a imagem onde desenhas
t    → o Point com (dx, dy) de quanto moves
origin → o Point centro de rotação/escala
angle  → quantos graus rodas
factor → por quanto multiplicas o tamanho

//Polygon
Tem draw próprio - Polyline desenha linhas abertas, Polygon desenha uma forma fechada e preenchida com fill
Tem clone próprio — porque tem um membro extra (fill) que o clone da Polyline não sabe copiar
protected Color fill — cor de preenchimento. É diferente do stroke da Polyline — stroke é a cor da linha, fill é a cor do interior

O que é o <g> (Group)?
É um contentor — agrupa vários elementos SVG juntos. Serve para aplicar transformações a todos os filhos de uma vez.

SVGElements.cpp

readSVG.cpp