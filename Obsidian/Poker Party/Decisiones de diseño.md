## Poker
Para implementar la validación de manos de póker me gustaría basarme en algún modelo ya implementado, este modelo debería de ser primero válido para la variante de Texas Hold'em (es la variante más popular de póker por lo que no debería de suponer un problema) y que sea fácilmente modificable, como el juego cuenta con numerosas modificaciones como:
- El número de cartas validadas puede variar, las cartas de tanto la mesa como de la mano se pueden eliminar, y los jugadores pueden tener más de dos cartas en la mano, haciendo que la validación de manos por jugador pueda tener un rango de cartas aproximado de 1-10, pudiendo llegar a más en algunas circunstancias.
- Las cartas pueden tener modificadores, haciendo que una misma carta se tenga que validar para más cosas que de normal, los modificadores en cartas actualmente contemplados son:
	- Carta de todos los palos
- Nuevos tipos de manos, al poder cambiarse las cartas, en la validación también se tendrá que contemplar el repóker (tener 5 cartas del mismo número)

Estos son algunos de los algoritmos / librerías populares que he encontrado:

**[PokerHandEvaluator - HenryRLee](https://github.com/HenryRLee/PokerHandEvaluator)**
	Poco modificable, esta librería funciona solo con las 52 cartas fijas de póker y con hasta 7 cartas, para funcionar, utiliza un algoritmo de hash perfecto en el que calcula la puntuación de cada mano de una tabla de hash precalculada, utilizar este algoritmo significaría entender a la perfección el algoritmo de hash, regenerar las tablas de hash y modificar muchas otras cosas más, ya que las constraints numeradas antes no están ni planteadas en este algoritmo. 



Otros repos encontrados:
- **[OMPEval](https://github.com/zekyll/OMPEval)**
- **[pokerstove](https://github.com/andrewprock/pokerstove)**
- https://pub.dev/packages/poker_hands
- https://www.nuget.org/packages/jetedrow.SnapCall
- **[SpecialKEval](https://github.com/konzak/SpecialKEval)**
- **[pokerbotic](https://github.com/thecppzoo/pokerbotic)**

https://www.tarczehamulcowe.com/blog/poker-hand-evaluation-algorithm-guide/


### Estrategias de comparación
#### Fuerza bruta
Calcula y comprueba todas las combinaciones de 5 cartas posibles, al haber la posibilidad de comprobar más de 7 cartas (lo normal en un juego de póker), las posibles combinaciones de cartas aumenta muchísimo:

| Numero de cartas | Combinaciones de 5 cartas |
| ---------------- | ------------------------- |
| 7                | 21                        |
| 8                | 56                        |
| 9                | 126                       |
| 12               | 792                       |
| 16               | 4368                      |
| 32               | 201376                    |
Siendo que en el juego puede haber ocasiones en el que un jugador pueda llegar a tener muchas cartas en la mano como 11, por combinaciones de items y consumibles, este tipo de algoritmo tendría que llegar a comprobar 4368 manos diferentes, algo que es totalmente inviable.

#### Tablas de búsqueda (precomputado)



#### Producto primo / Cactus Kev


#### Bitwise y hash perfecto
Este es el más eficiente pero el más costoso de implementar

