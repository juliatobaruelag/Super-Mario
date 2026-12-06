/** 
 * @file flower.hh
 * @brief Especificación de la clase Flower 
 * 
 */

 #ifndef FLOWER_HH
 #define FLOWER_HH
 
 #include "utils.hh"
 #include "window.hh"
 
 #ifndef NO_DIAGRAM
 #include <iostream>
 #endif
 
 /**
  * @class Flower
  * @brief Representa una flor en el juego que puede ser recolectada por Mario.
  *
  * La flor es un elemento que otorga a Mario la capacidad de augmentar su velocidad durante unos segundos.
  * 
  */

 class Flower {
 private:
     pro2::Pt pos_;  ///< Posición actual de la flor en el juego
 
 public:
     /**
      * @brief Constructor de la flor
      * @param pos Posición inicial donde se colocará la flor
      * @pre -
      * @post Crea una nueva flor en la posición especificada
      */
     Flower(pro2::Pt pos) : pos_(pos) {}
 
     /**
      * @brief Dibuja la flor en la ventana del juego
      * @param window ventana de juego
      * @pre La ventana debe estar inicializada
      * @post La flor se dibuja en su posición actual
      */
     void paint_flower(pro2::Window& window) const;
 
     /**
      * @brief Obtiene el rectángulo de la flor
      * @return Rectángulo que delimita la flor
      * @pre -
      * @post Devuelve el rectángulo que representa la flor
      */
     pro2::Rect get_rect() const {
         return {pos_.x - 5, pos_.y - 11, pos_.x + 5, pos_.y};
     }
 
 private:
     /**
      * @brief Sprite de la flor
      *
      */
     static const std::vector<std::vector<int>> flower_sprite_normal_;
 };
 
 #endif