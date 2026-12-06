/**  
 * @file lives.hh  
 * @brief Especificación de la clase Lives.
 */  

 #ifndef LIVES_HH  
 #define LIVES_HH  
 
 #include "utils.hh"  
 #include "window.hh"  
 #include "mario.hh"  
 #include "cua.hh"  
 #include "letters.hh"  
 
 #ifndef NO_DIAGRAM  
 #include <iostream>  
 #include <vector>  
 #include <cmath>  
 #endif  
 
 /**  
  * @class Lives  
  * @brief Gestiona las vidas de Mario y estadísticas (puntos, vuelos, flores) de Mario en cada una de las vidas.  
  */  
 class Lives {  
 private:  
     int numlives_;          ///< Número de vidas 
     int points_life_;       ///< Puntos acumulados en la vida actual.  
     int flights_life_;      ///< Vuelos utilizados en la vida actual.  
     int flowers_life_;     ///< Flores recolectadas en la vida actual.  
     Cua lives_information_; ///< Cola que almacena estadísticas históricas de vidas.  
 
 
 
 public:  
     /**  
      * @brief Constructor de la clase Lives.  
      * @param numlives Número inicial de vidas.  
      * @post Crea un objeto Lives con el número de vidas especificado y inicializa las estadísticas a cero.  
      */  
     Lives(int numlives) :  
         numlives_(numlives),  
         points_life_(0),  
         flights_life_(0),  
         flowers_life_(0),  
         lives_information_()  
     {}  
 
     /**  
      * @brief Dibuja los corazones que representan las vidas restantes.  
      * @param window Ventana donde se dibujarán las vidas.  
      * @param pos Posición central donde se dibujarán los corazones.  
      */  
     void paint_lives(pro2::Window& window, pro2::Pt pos) const;  
 
 
     /**  
      * @brief Obtiene el número de vidas restantes.  
      * @return Número actual de vidas.  
      */  
     int get_lives() const {  
         return numlives_;  
     }  
 
     /**  
      * @brief Reduce el número de vidas y guarda las estadísticas actuales. A este método se llama cuando se decrementa una vida.
      * @post Guarda los puntos/vuelos/flores de la vida actual en la cola y reinicia los contadores.  
      */  
     void decrease_lives() {  
         lives_information_.push(points_life_, flights_life_, flowers_life_);  
         points_life_ = flights_life_ = flowers_life_ = 0;  
         --numlives_;  
     }  
 
     /**  
      * @brief Incrementa los puntos de la vida actual.  
      * @post Aumenta los puntos. 
      */  
     void add_point_life() {  
         ++points_life_;    
     }  
 
     /**  
      * @brief Incrementa los vuelos usados en la vida actual.  
      * @post Aumenta el número de vuelos.
      */  
     void add_flight_life() {  
         ++flights_life_;   
     }  
 
     /**  
      * @brief Incrementa las flores recolectadas en la vida actual.  
      * @post Aumenta las flores recolectadas.
      */  
     void add_flower_life() {  
         ++flowers_life_;  
     }  

     /**  
      * @brief Pinta las estadísticas almacenadas en la cola.
      * @post Las estadísticas se pintan en la pantalla de game over.
      */  
     void paint_statistics_lives(pro2::Window& window, pro2::Pt pos) const{  
        lives_information_.paint_statistics(window,pos);  
    }  

 };  
 
 #endif  
 
