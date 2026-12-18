import java.awt.event.KeyAdapter;
import java.awt.event.KeyEvent;
import javax.swing.*;

public class Ultrajava {
    public static void main(String[] args) {
        Arena arena = new Arena();
        arena.mostrar();

        JFrame frame = arena.getFrame(); // Obtener el frame de la arena para agregar el KeyListener
        frame.addKeyListener(new KeyAdapter() {
            @Override
            public void keyPressed(KeyEvent e) {
                char key = Character.toUpperCase(e.getKeyChar());
                if (key == 'W' || key == 'A' || key == 'S' || key == 'D') {
                    arena.moverJugador(key);
                    arena.mostrar();
                } else if (key == '1') {
                    comprarVida(arena);
                } else if (key == '2') {
                    comprarEnergia(arena);
                } else if (key >= '3' && key <= '9') {
                    comprarArma(arena, key - '3');
                }
            }
        });
        
        // Solicitar enfoque del teclado al JFrame
        frame.requestFocusInWindow();

        // Actualizar la ventana cada segundo
        Timer timer = new Timer(1000, e -> {
            // Contar la cantidad de enemigos
            int cantidadEnemigos = arena.contarEnemigos();
            
            // Si no hay enemigos, llamar a nuevaRonda()
            if (cantidadEnemigos == 0) {
                arena.nuevaRonda();
            }

            // Mostrar el mapa
            arena.mostrar();
        });
        timer.start();
    }

    private static void comprarArma(Arena arena, int indiceArma) {
        arena.comprarArma(indiceArma);
    }
    private static void comprarVida(Arena arena) {
        arena.comprarVida();
    }
    private static void comprarEnergia(Arena arena) {
        arena.comprarEnergia();
    }
}