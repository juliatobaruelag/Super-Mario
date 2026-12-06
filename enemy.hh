/** @file enemy.hh
 *  @brief Especificación de la clase Enemy
 */

#ifndef ENEMY_HH
#define ENEMY_HH

#include "utils.hh"
#include "window.hh"

#ifndef NO_DIAGRAM
#include <iostream>
#include <vector>
#include <list>
#include <cmath>
#endif

/**
 * @class Enemy
 * @brief Representa una mariposa enemiga que dispara bolas de fuego a Mario.
 * 
 * La mariposa enemiga se mueve de derecha a izquierda y dispara bolas de fuego periódicamente hacia abajo.
 * Mario puede ser golpeado por estas bolas de fuego, en este caso, pierde una vida. Las bolas de fuego del enemigo se almacenan en una lista
 * dado que nos permite id actualizando la posición de cada bola independientemente de si se encuentran al frente o al final de la cola. Las posiciones
 * se van actualizando ya que las bolas van cayendo. Las bolas se eliminan de la lista cuando impactan con Mario o cuando se salen de la pantalla.
 */

class Enemy {

private:
    pro2::Pt pos_;              ///< Posición actual del enemigo
    pro2::Pt mid_;              ///< Posición de referencia para el movimiento
    int shoot_freq_;            ///< Frecuencia de disparo de bolas de fuego
    std::list<pro2::Pt> fireballs_;  ///< Lista de bolas de fuego activas

    /// Sprite del enemigo
    static const std::vector<std::vector<int>> enemy_sprite_normal_;
    /// Sprite de las bolas de fuego
    static const std::vector<std::vector<int>> fireball_sprite;

public:
    /**
     * @brief Constructor de la clase Enemy
     * @pre -
     * @post El enemigo se inicializa en la posición dada con una frequencia determinada
     * @param pos Posición inicial del enemigo
     */
    Enemy(pro2::Pt pos)
        : pos_(pos), mid_(pos), shoot_freq_(50) {}

    /**
     * @brief Dibuja el enemigo y sus bolas de fuego en la ventana
     * @pre La ventana debe estar inicializada 
     * @post El enemigo y las bolas de fuego se dibujan en la ventana
     * @param window ventana del juego
     */
    void paint_enemy(pro2::Window& window) const;

    /**
     * @brief Actualiza la posición del enemigo y las bolas de fuego. Cuando el contador de la frequencia llega a 0 se añade una nueva bola a la lista
     * @pre La ventana debe estar inicializada 
     * @post La posición del enemigo se actualiza se generan nuevas bolas. Cuando las bolas salen de la pantalla se eliminan de la lista.
     * @param window ventana del juego
     */
    void update_enemy(pro2::Window& window);


    /**
     * @brief Obtiene el rectángulo  del enemigo
     * @pre Ninguna
     * @post Devuelve el rectángulo 
     * @return Rectángulo del enemigo
     */
    pro2::Rect get_rect() const {
        return {pos_.x - 6, pos_.y - 6, pos_.x + 5, pos_.y + 8};
    }

    /**
     * @brief Comprueba si Mario ha sido golpeado por una bola de fuego de las que se encuentran en la lista
     * @pre Ninguna
     * @post Las bolas de fuego que colisionan son eliminadas
     * @param rect_mario Rectángulo de colisión de Mario
     * @return true si Mario fue golpeado, false en caso contrario
     */
    bool is_mario_shoot(pro2::Rect rect_mario);
};

#endif