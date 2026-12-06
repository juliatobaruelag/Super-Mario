/** @file finder.hh
 *  @brief Implementación de la clase Finder
 */

#include "utils.hh"
#ifndef NO_DIAGRAM
#include <map>
#include <set>
#include <vector>
#endif

/** @class Finder
 *  @brief Especificación de la clase Finder
 *        Esta clase sirve para optimizar el juego y poder pintar solo los objetos que se encuentran en el rectángulo de la cámara.
 *        La clase Finder está implementada dividiendo el juego en una cuadrícula con cuadrados de N*N, de esta manera agrupamos los objetos
 *        del juego según el cuadrado en el que se encuentran.
 *     
 *  @tparam T tipo de objeto
 *  
 */
template <typename T>
class Finder {

private:
    /**
     * @brief La clase está implementada con dos maps, positions que está indexado por los top_left de cada cuadrado y contiene un set de los punteros a los 
     * objetos que se encuentran en ese cuadrado. 
     */
    std::map<pro2::Pt, std::set< T*>> positions_;

    /**
     * @brief El map objects contiene los rectángulos anteriores de cada uno de los objetos. Es necesario porque en el update
     * se ha de saber la última posición de los objetos para saber de qué cuadrados lo hemos de eliminar para posteriormente añadirlo en los cuadrados donde se
     * encuentran actualmente. Si no lo hiciéramos, dejaríamos objetos en cuadrados donde ya no se encuentran.
     */
    std::map<T*, pro2::Rect> objects_; 
    int N_;  

public:
    /**
     * @brief Constructora de Finder
     */
    Finder() : N_(80) {}

    /**
     * @brief Añade un objeto al Finder. 
     * En esta función buscamos el cuadrado respectivo para el top_left y el bottom_right del objeto que queremos añadir, para poder 
     * añadirlo en todos los cuadrados con los que intersecta. Además, se añade el objeto al map objects para guardar su respectivo rectángulo.
     *
     * @param t Puntero al objeto a añadir
     *
     * \pre t ha de disponer de una función get_rect
     * 
     * \post El objeto al que apunta t se ha añadido al Finder
     */
    void add(T *t) {
        pro2::Rect rect_obj = (*t).get_rect();
        objects_[t] = rect_obj;

        //Pt top_left
        pro2::Pt top_left = find_square({rect_obj.left, rect_obj.top});
  
        //Pt bottom_right
        pro2::Pt bottom_right = find_square({rect_obj.right, rect_obj.bottom});

        for (int i = top_left.y; i <= bottom_right.y; i += N_) {
            for (int j = top_left.x; j <= bottom_right.x; j += N_) {
                positions_[pro2::Pt{j, i}].insert(t);
            }
        }
    }

    /**
     * @brief Actualiza un objeto del Finder. 
     * Para poder actualizar el objeto primero lo hemos de eliminar del cuadrado donde se encontraba antes, usando el rectángulo que tenemos guardado en el map de 
     * objects. Una vez eliminado, se añade al map de positions para poder añadir el puntero a cada uno de los cuadrados que intersecta una vez ha sido actualizado.
     *
     * @param t Puntero al objeto a actualizar
     *
     * \pre t ha de disponer de una función get_rect
     * 
     * \post El objeto al que apunta t ha sido actualizado
     */
    void update( T *t) {
        auto it = objects_.find(t); 
        pro2::Rect rect_old = (*it).second;
        pro2::Rect rect_new = (*t).get_rect(); 

        objects_[t] = rect_new;

        pro2::Pt top_left_old = find_square({rect_old.left, rect_old.top});
        pro2::Pt bottom_right_old = find_square({rect_old.right, rect_old.bottom});

        pro2::Pt top_left_new = find_square({rect_new.left, rect_new.top});
        pro2::Pt bottom_right_new = find_square({rect_new.right, rect_new.bottom});
       
        for (int i = top_left_old.y; i <= bottom_right_old.y; i += N_) {
            for (int j = top_left_old.x; j <= bottom_right_old.x; j += N_) {
                auto it = positions_.find({j, i});
                auto it2 = (*it).second.find(t);
                (*it).second.erase(it2);
            }
        }

        for (int i = top_left_new.y; i <= bottom_right_new.y; i += N_) {
            for (int j = top_left_new.x; j <= bottom_right_new.x; j += N_) {
                positions_[pro2::Pt{j, i}].insert(t);
            }
        }
    }

    /**
     * @brief Elimina un objeto del Finder. Lo borramos tanto del map de objects como de cada uno de los cuadrados en los que se encuentra en el map de positions.
     *
     * @param t Puntero al objeto a eliminar
     *
     * \pre t ha de disponer de una función get_rect
     * 
     * \post El objeto al que apunta t ha sido eliminado del Finder
     */
    void remove(T *t) {
        pro2::Rect rect_obj = (*t).get_rect();
        objects_.erase(t);
  
        pro2::Pt top_left = find_square({rect_obj.left, rect_obj.top});
     
        pro2::Pt bottom_right = find_square({rect_obj.right, rect_obj.bottom});
    
        for (int i = top_left.y; i <= bottom_right.y; i += N_) {
            for (int j = top_left.x; j <= bottom_right.x; j += N_) {
                auto it = positions_.find({j, i});
                if (it != positions_.end()) {
                    auto it2 = (*it).second.find(t);
                    (*it).second.erase(it2);
                }
            }
        }
    }
       
    /**
     * @brief Retorna un set con los punteros a los objetos que intersectan con el rectángulo. En esta función es imprescindible ver si los rectángulos correspondientes a los
     * objetos intersectan con el cuadrado que estamos recorriendo en ese momento ya que es posible que dentro de un mismo cuadrado haya objetos que intersectan con 'rect' y otros que no.
     * De esta manera podemos añadir al set que devolvemos solo los objetos que intersectan con 'rect'.
     *
     * @param rect El rectángulo de búsqueda
     * 
     * \pre El tipo de objeto ha de disponer de la función get_rect.
     * 
     * \post Se devuelve un set con los punteros a los objetos que intersectan con rect.
     *
     * @returns Un conjunto de punteros a objetos en un set cuyos rectángulos intersectan con 'rect'.
     */
    std::set< T *> query(pro2::Rect rect) const {
        std::set< T*> obj_intersect;
        pro2::Pt top_left_r = find_square({rect.left, rect.top});
     
        pro2::Pt bottom_right_r = find_square({rect.right, rect.bottom});

        for (int i = top_left_r.y; i <= bottom_right_r.y; i += N_) {
            for (int j = top_left_r.x; j <= bottom_right_r.x; j += N_) {
                auto it = positions_.find(pro2::Pt{j, i});
                if (it != positions_.end()) {
                    auto it2 = (*it).second.begin();
                    while (it2 != (*it).second.end()) {
                        pro2::Rect rect_obj = (*it2)->get_rect();
                        if (collide_rect(rect, rect_obj)) {
                            obj_intersect.insert(*it2);
                        }
                        ++it2;
                    }
                }
            }
        }
        return obj_intersect;
    }

private:
    /**
     * @brief Dado un top_left del rectángulo de un objeto se devuelve un Pt que corresponde al top_left del cuadrado donde se encuentra. 
     *
     * @param pt_obj top_left del rectángulo del objeto
     *
     * \pre pt_obj ha de ser un punto válido
     * 
     * \post Se devuelve un Pt que indica el cuadrado al que corresponde pt_obj
     * 
     * @returns Pt correspondiente al cuadrado donde se encuentra el top_left
     */
    pro2::Pt find_square(pro2::Pt pt_obj) const {
        int x = (pt_obj.x / N_) * N_;
        int y = (pt_obj.y / N_) * N_;
        return pro2::Pt{x, y};
    }

};