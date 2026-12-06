/**
 * @file mario.hh
 * @brief Especificación de la clase Mario
 */

 #ifndef MARIO_HH
 #define MARIO_HH
 
 #include "platform.hh"
 #include "utils.hh"
 #include "window.hh"
 
 #ifndef NO_DIAGRAM
 #include <iostream>
 #include <vector>
 #include <set>
 #endif
 
 /**
  * @class Mario
  * @brief Representa al personaje principal del juego (Mario). Como novedades a esta clase se ha añadido un bool accelerate que al estar True hace que la velocidad sea modificada 
  * en el update de Mario para hacer que sea más rápido. La duración de este poder se establece con accel_duration que indica los frames en los que la velocidad de Mario se augmenta.
  * De la misma manera hay un bool para flying que si está a True hace que se modifique la física de Mario en el update. La duración del vuelo se establece con flight_duration.
  * 
  * 
  */
 class Mario {
 private:
     pro2::Pt pos_;              ///< Posición actual (coordenadas x,y)
     pro2::Pt last_pos_;         ///< Posición en el frame anterior  
     pro2::Pt last_grounded_pos_;///< Última posición sobre platform
     pro2::Pt speed_ = {0, 0};   ///< Velocidad actual (x,y)
     pro2::Pt accel_ = {0, 0};   ///< Aceleración aplicada
     int accel_time_ = 0;        ///< Frames restantes de aceleración
     bool grounded_ = false;     ///< True si está sobre una plataforma
     bool looking_left_ = false; ///< Dirección hacia donde mira (izquierda/derecha)
     
     int jump_key_;             
     int left_key_;            
     int right_key_;         
     
     int points_;               ///< Puntos acumulados
     
     bool accelerate_;          ///< Si es True el estado de boost está activado
     int accel_duration_;       ///< Duración del boost en frames
     
     bool flying_;             ///< Si es True el estado de vuelo está activado
     int fly_duration_;        ///< Duración del vuelo en frames
     
     /**
      * @brief Aplica las físicas básicas de movimiento
      * @post Actualiza la posición según velocidad y gravedad
      */
     void apply_physics_();
     
 public:
     /**
      * @brief Constructor de la clase Mario
      * @param pos Posición inicial
      * @param jumpk Tecla para saltar
      * @param leftk Tecla para mover izquierda
      * @param rightk Tecla para mover derecha
      * @post Crea instancia de Mario con valores iniciales
      */
     Mario(pro2::Pt pos, int jumpk, int leftk, int rightk) : 
         pos_(pos),
         last_pos_(pos),
         last_grounded_pos_(pos),
         jump_key_(jumpk),
         left_key_(leftk),
         right_key_(rightk),
         points_(0),
         accelerate_(false),
         accel_duration_(50),
         fly_duration_(80),
         flying_(false)
     {}
     
     /**
      * @brief Dibuja a Mario en la ventana
      * @param window Referencia a la ventana de juego
      */
     void paint(pro2::Window& window) const;
     
     /**
      * @brief Obtiene posición actual
      * @return Coordenadas (x,y) actuales
      */
     pro2::Pt pos() const {
         return pos_;
     }
     
     /**
      * @brief Establece posición Y
      * @param y Nueva coordenada vertical
      */
     void set_y(int y) {
         pos_.y = y;
     }
     
     /**
      * @brief Comprueba si está en el suelo
      * @return True si está sobre plataforma
      */
     bool is_grounded() const {
         return grounded_;
     }
     
     /**
      * @brief Establece estado grounded
      * @param grounded Nuevo estado
      */
     void set_grounded(bool grounded) {
         grounded_ = grounded;
         if (grounded_) {
             speed_.y = 0;
         }
     }
     
    
     void toggle_grounded() {
         set_grounded(!grounded_);
     }
     
     /**
      * @brief Realiza acción de salto
      * @post Aplica fuerza vertical si está grounded
      */
     void jump();
     
     /**
      * @brief Actualiza estado del personaje
      * @param window Ventana de juego
      * @param platforms Conjunto de plataformas
      */
     void update(pro2::Window& window, std::set<Platform*>& platforms);
     
     /**
      * @brief Añade puntos
      * @post Incrementa contador de puntos
      */
     void add_points(){
         ++points_;
     }
     
     /**
      * @brief Obtiene puntos acumulados
      * @return Cantidad de puntos
      */
     int get_points() const{
         return points_;
     }
 
     /**
      * @brief Establece nueva posición
      * @param pos_new Nueva posición (x,y)
      */
     void set_pos(pro2::Pt pos_new){
         pos_=pos_new;
     }
     
     /**
      * @brief Vuelve a la última posición en la plataforma
      * @post Posiciona en el último grounded
      */
     void back_to_position(){
         last_grounded_pos_={last_grounded_pos_.x, last_grounded_pos_.y};
         pos_ = last_grounded_pos_;
         last_pos_ = last_grounded_pos_;
     }
 
     /**
      * @brief Activa modo boost
      * @post Habilita movimiento acelerado
      */
     void boost(){
         accelerate_=true;
     }
 
     /**
      * @brief Activa modo vuelo
      * @post Habilita movimiento de volar
      */
     void fly_mode(){
         flying_=true;
     }
     
     /**
      * @brief Obtiene rectángulo de colisión
      * @return Rectángulo que delimita al personaje
      */
     pro2::Rect get_rect() const {
         return {pos_.x-6, pos_.y-15, pos_.x+6, pos_.y};
     }
 
 private:
     /// Sprites para diferentes estados
     static const std::vector<std::vector<int>> mario_sprite_normal_;
     static const std::vector<std::vector<int>> mario_sprite_flower_;
     static const std::vector<std::vector<int>> mario_sprite_with_wings_;
 };
 
 #endif