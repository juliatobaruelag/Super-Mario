/**
 * @file utils.hh
 * @brief Especificación de funciones utilitarias para gráficos y colisiones
 */

 #ifndef UTILS_HH
 #define UTILS_HH
 
 #ifndef NO_DIAGRAM
 #include <vector>
 #endif
 #include "geometry.hh"
 #include "window.hh"
 
 namespace pro2 {
 
 /**
  * @brief Dibuja una línea horizontal en la ventana
  * @param window Ventana 
  * @param xini Coordenada X inicial
  * @param xfin Coordenada X final 
  * @param y Coordenada Y constante
  * @param color Color de la línea (blanco por defecto)
  */
 void paint_hline(pro2::Window& window, int xini, int xfin, int y, pro2::Color color = pro2::white);
 
 /**
  * @brief Dibuja una línea vertical en la ventana
  * @param window Ventana 
  * @param x Coordenada X constante
  * @param yini Coordenada Y inicial
  * @param yfin Coordenada Y final
  * @param color Color de la línea (blanco por defecto)
  */
 void paint_vline(pro2::Window& window, int x, int yini, int yfin, pro2::Color color = pro2::white);
 
 /**
  * @brief Dibuja un sprite/textura en la ventana
  * @param window Ventana objetivo
  * @param orig Posición de la esquina superior izquierda del sprite
  * @param sprite Matriz de colores que representa la imagen
  * 
  */
 void paint_sprite(pro2::Window& window,
                  pro2::Pt orig,
                  const std::vector<std::vector<int>>& sprite,
                  bool mirror);
 
 }  // namespace pro2
 
 /**
  * @brief Dibuja un cuadrado con borde en la ventana
  * @param window Ventana objetivo
  * @param rect Área del cuadrado
  * @param color Color del relleno
  * @param size Grosor del borde
  */
 void paint_square(pro2::Window& window, pro2::Rect& rect, pro2::Color color, int size);
 
 /**
  * @brief Dibuja un rectángulo sólido en la ventana
  * @param window Ventana objetivo
  * @param rect Área del rectángulo
  * @param color Color de relleno
  */
 void paint_rect(pro2::Window& window, pro2::Rect& rect, pro2::Color color);
 
 /**
  * @brief Detecta colisión entre dos rectángulos
  * @param rect1 Primer rectángulo
  * @param rect2 Segundo rectángulo
  * @return true si hay superposición, false en caso contrario
  */
 bool collide_rect(pro2::Rect& rect1, pro2::Rect& rect2);
 
 #endif