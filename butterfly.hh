/** @file butterfly.hh
 *  @brief Especificación de la clase Butterfly
 */

#ifndef BUTTERFLY_HH
#define BUTTERFLY_HH

#include "utils.hh"
#include "window.hh"

#ifndef NO_DIAGRAM
#include <iostream>
#include <vector>
#include <cmath>
#endif

/**
 * @enum movements
 * @brief Enumera los tipos de movimiento posibles para la mariposa
 */
enum movements { horizontal, vertical, none };

/**
 * @class Butterfly
 * @brief Representa una mariposa que puede ser atrapada por Mario.
 *
 * La mariposa se inicializa con una posición y un tipo de movimiento.
 * 
 */

class Butterfly {

private:
    pro2::Pt pos_;              ///< Posición actual de la mariposa
    pro2::Pt mid_;              ///< Posición media de referencia para el movimiento
    movements move_;            ///< Tipo de movimiento (horizontal, vertical o ninguno)
    int dist_;                  ///< Amplitud del movimiento sinusoidal
    bool special_;              ///< Bool que indica si se trata de una mariposa especial, en este caso esta a true.
  
public:

    //Contructora
    /**
     * @brief Constructor con parámetros
     * @param pos Posición inicial de la mariposa
     * @param move Tipo de movimiento (horizontal, vertical o ninguno)
     * @param special True si es una mariposa especial, false en caso contrario

     * \pre Pt ha de ser un punto válido
     * \post La mariposa se crea en la posición indicada, con el tipo de movimiento indicado.
     */
    Butterfly(pro2::Pt pos, movements move, bool special)
        : pos_(pos), mid_(pos), move_(move),dist_(10),special_(special) {}

    /**
     * @brief Actualiza la posición de la mariposa según el tipo de movimiento
     * @param window Ventana donde se dibuja la mariposa 
     * \pre La ventana debe estar inicializada
     * \post La posición de la mariposa se modifica de forma sinusoidal dependiendo si el movimiento es vertical o horizontal
     */

    void update_butterfly(pro2::Window& window);

    /**
     * @brief Dibuja la mariposa en la ventana
     * @param window Ventana donde se pintará la mariposa
     * \pre La ventana debe estar inicializada
     * \post La mariposa se dibuja en su posición actual en la ventana
     */
    void paint_butterfly(pro2::Window& window) const;

    /**
     * @brief Devuelve la posición actual de la mariposa
     * @return Posición actual 
     * \pre Cierto
     * \post Se retorna la posición actual de la mariposa sin modificarla
     */
    pro2::Pt pos() const {
        return pos_;
    }

    /**
     * @brief Devuelve un Rect que corresponde al rectangulo que delimita la mariposa
     * @return Rectangulo mariposa
     * \pre Cierto
     * \post Se retorna un Rect que delimita la mariposa
     */
    pro2::Rect get_rect() const {
        return {pos_.x - 6, pos_.y - 6, pos_.x + 5, pos_.y + 8};
    }

     /**
     * @brief Nos indica si se trata de una mariposa normal o una especial
     * @return True si es especial, false en caso contrario
     * \pre Cierto
     * \post True si es una mariposa especial
     */

    bool is_special() const{
        return special_;
    }



private:
    /**
     * @brief Sprite de la mariposa
     */
    static const std::vector<std::vector<int>> butterfly_sprite_normal_;
    static const std::vector<std::vector<int>> butterfly_sprite_special_;
};

#endif