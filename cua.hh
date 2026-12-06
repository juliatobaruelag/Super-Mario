/**
 * @file cua.hh
 * @brief Implementación de una cola para gestionar estadísticas de las vidas
 */

 #ifndef CUA_HH
 #define CUA_HH

 
 #include "utils.hh"
 #include "window.hh"
 #include "letters.hh"

 #ifndef NO_DIAGRAM
 #include <iostream>
 #endif

 using namespace std;
 
 /**
  * @class Cua
  * @brief Cola que almacena información de estadísticas por vida
  *
  * Gestiona los datos acumulados (puntos, vuelos, flores) para cada vida del jugador, permitiendo acceso a la información de las 3 vidas. He añadido un método que pinta la información de las estadísticas
  * de cada una de las vidas. En este método usamos un iterador en lugar de hacer pop para poder mantener la información guardada en la cola. 
  * Si hicieramos pop dejariamos la cola vacía en el primer frame y no podriamos seguir pintando su contenido en los siguientes.  
  */

 class Cua {
 private:
 
     /**
      * @struct Live_info
      * @brief Contiene las estadísticas acumuladas en una vida
      */
     struct Live_info {
         int points;             ///< Puntos obtenidos en la vida
         int flights;            ///< Vuelos realizados en la vida
         int flowers_collected;  ///< Flores recolectadas en la vida
     };
 
     /**
      * @struct Item  
      * @brief Nodo de la cola que contiene Live_info
      */
     struct Item {
         Live_info information;  ///< Datos estadísticos de la vida
         Item *next;            ///< Puntero al siguiente elemento
     };
 
     Item *first;        ///< Puntero al primer elemento de la cola
     Item *last;         ///< Puntero al último elemento de la cola
     int _size;          ///< Número de elementos en la cola
 
     /**
      * @brief Elimina todos los elementos de la cola
      * @param item Puntero al primer elemento a eliminar
      */
     void deleteItems(Item *item) {
         while (item != NULL) {
             Item *aux = item;
             item = item->next;
             delete aux;
         }
     }

      /**
      * @brief Pinta las estadísticas de una sola vida
      * @param window Window del juego
      * @param pos Punto donde se pinta la información
      * @param paint Puntero al Item del cual queremos pintar la información
      * @post La información de una vida se pinta en la pantalla
      */
     void paint_statistics_one_life(pro2::Window& window, pro2::Pt pos, Item *paint) const{

        Live_info info_paint=paint->information;
        paint_letters(window, pos, "POINTS");
        paint_numbers(window, {pos.x+50, pos.y}, info_paint.points);
        paint_letters(window, {pos.x, pos.y+10}, "FLOWERS");
        paint_numbers(window, {pos.x+50, pos.y+10}, info_paint.flowers_collected);
 
        paint_letters(window, {pos.x, pos.y+20}, "FLIGHTS");
        paint_numbers(window, {pos.x+50, pos.y+20}, info_paint.flights);
     }
   
 public:
     /**
      * @brief Constructor de la cola
      * @post Crea una cola vacía
      */
     Cua() {
         first = last = NULL;
         _size = 0;
     }
 
     /**
      * @brief Destructor de la cola
      * @post Libera toda la memoria ocupada por los nodos
      */
     ~Cua() {
         deleteItems(first);
         _size = 0;
     }
 
     
     /**
      * @brief Añade un nuevo elemento al final de la cola
      * @param points Puntos obtenidos en la vida
      * @param flights Vuelos realizados en la vida
      * @param flowers Flores recolectadas en la vida
      * @post El tamaño de la cola aumenta en 1
      */
     void push(int points, int flights, int flowers) {
         Live_info new_info;
         new_info.points = points;
         new_info.flights = flights;
         new_info.flowers_collected = flowers;

         Item *pitem = new Item();
         pitem->information = new_info;
         pitem->next = NULL;

         if (first == NULL) {
             first = last = pitem;
             _size = 1;
             return;
         }
         last->next = pitem;
         last = pitem;
         _size++;
     }

     /**
      * @brief Pinta las estadísticas de cada una de las vidas
      * @param window Window del juego
      * @param pos Punto donde se empieza a pintar la información
      * @post La información se pinta en la pantalla
      */
     void paint_statistics(pro2::Window& window, pro2::Pt pos) const{
        Item* p = first;
        while(p != NULL){
            paint_statistics_one_life(window,{pos.x,pos.y},p);
            pos.x+=70;
            p = p->next;
        } 
     }
     
     
 };

 #endif