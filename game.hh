/** 
 * @file game.hh
 * @brief Especificación de la clase Game (Juego Principal)
 */

 #ifndef GAME_HH
 #define GAME_HH
 
 #include "mario.hh"
 #include "butterfly.hh"
 #include "platform.hh"
 #include "utils.hh"
 #include "letters.hh"
 #include "window.hh"
 #include "finder.hh"
 #include "flower.hh"
 #include "enemy.hh"
 #include "lives.hh"
 
 #ifndef NO_DIAGRAM 
 #include <vector> 
 #include <list>
 #include <cstdlib>
 #endif
 
 /**
  * @class Game
  * @brief Clase principal que gestiona toda la ejecución del juego
  *
  * Controla todos los elementos del juego: personajes, plataformas, enemigos,
  * flores y la interacción entre ellos. También maneja la cámara, colisiones y
  * el estado general del juego.
  */
 class Game {
 private:
     // Elementos del juego
     Mario mario_;                      ///< personaje principal
     std::vector<Platform> platforms_;  ///< Vector de plataformas
     std::list<Butterfly> butterflies_;      ///< Lista de mariposas en el juego
     std::list<Flower> flowers_;             ///< Lista de flores recolectables
     std::list<Enemy> enemies_;              ///< Lista de enemigos
 
     // Sistemas de búsqueda y visibilidad
     Finder<Platform> finder_platforms_;      
     std::set<Platform*> platforms_visible_; 
     
     Finder<Butterfly> finder_butterflies_;  
     std::set<Butterfly*> butterflies_visible_; 
     
     Finder<Flower> finder_flowers_;         
     std::set<Flower*> flowers_visible_;    
     
     Finder<Enemy> finder_enemies_;           
     std::set<Enemy*> enemies_visible_;      
 
   
     bool finished_;       ///< Indica si el juego ha terminado
     bool paused_;         ///< Indica si el juego está pausado
     bool game_over_;      ///< Indica si el juego ha terminado cuando mario pierde sus vidas
     int number_platforms_;///< Número total de plataformas generadas
 
     Lives lives_;         ///< Vidas de Mario
 
     
     /**
      * @brief Procesa las entradas del teclado
      * @param window Referencia a la ventana del juego
      */
     void process_keys(pro2::Window& window);
 
     /**
      * @brief Actualiza todos los objetos visibles en la pantalla
      * @param window Referencia a la ventana del juego
      * @pre La ventana debe estar inicializada
      * @post Todos los objetos visibles son actualizados
      */
     void update_objects(pro2::Window& window);
 
     /**
      * @brief Actualiza las vidas de Mario, si Mario pierde una vida se decrementan y en caso de llegar a 0 se pone a true game_over_
      */
     void update_lives();
 
     /**
      * @brief Actualiza la posición de la cámara según el movimiento de Mario
      * @param window Referencia a la ventana del juego
      */
     void update_camera(pro2::Window& window);
 
     /**
      * @brief Gestiona la recolección de mariposas por parte de Mario. En caso de colisionar con una mariposa especial se llama al método que hace volar a Mario.
      * Cuando se detecta colision con cualquiera de las dos mariposas se actualiza la puntuación.
      * @param b Puntero a la mariposa a recolectar
      */
     void collect(Butterfly* b);
 
     /**
      * @brief Gestiona la recolección de flores por parte de Mario. En caso de coger una flor se llama al mètodo boost Mario que hace que Mario vaya más rápido.
      * @param f Puntero a la flor a recolectar.
      */
     void collect_flowers(Flower* f);
     
     /**
      * @brief Dibuja la puntuación en pantalla.
      * @param window Referencia a la ventana del juego
      */
     void paint_score(pro2::Window& window) const;
 
     /**
      * @brief Dibuja el borde del área de juego
      * @param window Referencia a la ventana del juego
      */
     void paint_game_rectangle(pro2::Window& window) const;
 
 public:
     /**
      * @brief Constructor del juego
      * @param width Ancho inicial de la ventana
      * @param height Alto inicial de la ventana
      * @post Crea un nuevo juego con plataformas, enemigos y objetos
      */
     Game(int width, int height);
  
     /**
      * @brief Actualiza el estado del juego
      * @param window Referencia a la ventana del juego
      */
     void update(pro2::Window& window);
     
     /**
      * @brief Dibuja todos los elementos del juego
      * @param window Referencia a la ventana del juego
      * @pre La ventana debe estar inicializada
      * @post Todos los elementos visibles son renderizados
      */
     void paint(pro2::Window& window) const;
 
     /**
      * @brief Comprueba si el juego debe terminar
      * @return true si el juego debe finalizar, false en caso contrario
      */
     bool is_finished() const {
         return finished_;
     }
 
 private:
     static constexpr int sky_blue = 0xB0E0E6; ///< Color azul cielo para el fondo
 };
 
 #endif