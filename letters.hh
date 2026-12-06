/** @file letters.hh
 *  @brief Funciones para pintar letras y números en pantalla
 */

 #ifndef LETTERS_HH
 #define LETTERS_HH
 
 #include "utils.hh"
 #include "window.hh"

 
 /**
  * @brief Dibuja un dígito numérico en la ventana.
  * @param windows Ventana en la que se dibuja el dígito
  * @param pos Posición central donde se debe pintar el dígito
  * @param letter Número entre 0 y 9 que representa el dígito a pintar
  * \pre El número debe estar en el rango [0, 9]
  * \post El dígito se dibuja centrado en la posición indicada
  */
 void write_digit(pro2::Window& windows, pro2::Pt pos, int letter);
 
 /**
  * @brief Dibuja un número dígito a dígito
  * @param window Ventana en la que se pinta el número
  * @param pos Posición desde donde se empieza a pintar el número
  * @param n Número entero positivo que se va a dibujar
  * \pre n debe ser >= 0
  * \post El número se pinta de derecha a izquierda, empezando en la posición indicada
  */

 void paint_numbers(pro2::Window& window, pro2::Pt pos, int n);
 
 /**
  * @brief Dibuja una cadena de letras mayúsculas en la ventana.
  * @param window Ventana donde se pintan las letras
  * @param pos Posición inicial donde comienza el texto
  * @param p String en mayúsculas a pintar
  * \pre Todos los caracteres de la cadena deben estar entre 'A' y 'Z'
  * \post Cada letra se dibuja desde la posición inicial
  */
 void paint_letters(pro2::Window& window, pro2::Pt pos, std::string p);

 
 #endif