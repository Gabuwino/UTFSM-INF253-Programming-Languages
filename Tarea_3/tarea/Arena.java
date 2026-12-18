import java.awt.*;
import java.util.HashSet;
import java.util.Random;
import java.util.Scanner;
import java.util.Set;
import javax.swing.*;

public class Arena {
    private int ronda;
    private final int filas = 16;
    private final int columnas = 25;
    private final int tamano = filas*columnas;
    private final String[] mapa;
    private final Jugador jugador;
    private final JFrame frame;
    private final JTextArea mapArea;
    private final Terminal terminal;

    public Arena() {
        ronda = 0;
        mapa = new String[tamano];
        jugador = new Jugador(60, 100, null);
        for (int i = 0; i < tamano; i++) {
            mapa[i] = "  ";
        }
        mapa[212] = "♦";
        mapa[387] = "J";
        jugador.setPos(387);

        mapArea = new JTextArea();
        mapArea.setFont(new Font("Arial", Font.BOLD, 20));
        mapArea.setEditable(false);

        JScrollPane scrollPane = new JScrollPane(mapArea);
        frame = new JFrame("Mapa de la Arena");
        frame.setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        frame.add(scrollPane);
        frame.setSize(800, 650);
        frame.setVisible(true);

        terminal = new Terminal();
        generarEnemigos(3);
    }

    public void mostrar() {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < tamano; i++) {
            sb.append(" | ").append(mapa[i]);
            if ((i + 1) % columnas == 0) {
                sb.append(" |\n");
            }
        }
        sb.append("\nRonda: ").append(ronda + 1).append("      Vida del jugador: ");
        sb.append(jugador.getVida()).append("      Pts: ").append(jugador.getP_Points()).append("\n");
        if (jugadorCercaEnemigo()) {
            sb.append("\n¡Modo pelea! (no lo programe xd)");
        }
        if (jugadorCercaTerminal()) {
            terminal.agregarOpcionesCompra(sb);
        }
        mapArea.setText(sb.toString());
    }

    public void nuevaRonda() {
        ronda++;

        // Teletransportar al jugador al inicio
        mapa[jugador.getPos()] = "  ";
        mapa[213] = "J";
        jugador.setPos(213);

        // Generar enemigos en posiciones aleatorias
        generarEnemigos(4);
    }

    private void generarEnemigos(int n) {
        Random random = new Random();
        Set<Integer> posicionesEnemigos = new HashSet<>();
        while (posicionesEnemigos.size() < n) {
            int posicionAleatoria = random.nextInt(tamano);
            if (posicionAleatoria != 212 && posicionAleatoria != 213 && mapa[posicionAleatoria].equals("  ")) {
                posicionesEnemigos.add(posicionAleatoria);
            }
        }
    
        // Colocar a los enemigos en las posiciones generadas aleatoriamente
        for (Integer posicion : posicionesEnemigos) {
            // Instanciar un enemigo aleatorio (Torre o Lancero)
            Enemigo enemigo;
            int tipoEnemigo = random.nextInt(3);
        switch (tipoEnemigo) {
            case 0:
                enemigo = new Torre();
                break;
            case 1:
                enemigo = new Lancero();
                break;
            default:
                enemigo = new Mutante();
                break;
        }
            // Colocar al enemigo en el mapa
            mapa[posicion] = String.valueOf(enemigo.getRepresentation());
        }
    }

    public void moverJugador(char movimiento) {
        if (jugadorCercaEnemigo()) {
            return;
        }
        int nuevaPosicion = -1;

        switch (movimiento) {
            case 'W':
                nuevaPosicion = jugador.getPos() - columnas;
                break;
            case 'S':
                nuevaPosicion = jugador.getPos() + columnas;
                break;
            case 'A':
                if (jugador.getPos() % columnas != 0) {
                    nuevaPosicion = jugador.getPos() - 1;
                }
                break;
            case 'D':
                if (jugador.getPos() % columnas != 24) {
                    nuevaPosicion = jugador.getPos() + 1;
                }
                break;
            default:
                return;
        }

        if (nuevaPosicion >= 0 && nuevaPosicion < tamano && mapa[nuevaPosicion]=="  ") {
            mapa[jugador.getPos()] = "  ";
            mapa[nuevaPosicion] = "J";
            jugador.setPos(nuevaPosicion);
        }
    }

    public JFrame getFrame() {
        return frame;
    }

    public boolean jugadorCercaEnemigo() {
        int jugadorPosicion = jugador.getPos();
        int[] posicionesEnemigos = new int[tamano];
        int index = 0;
    
        // Obtener las posiciones de los enemigos
        for (int i = 0; i < tamano; i++) {
            if (mapa[i].equals("T") || mapa[i].equals("L") || mapa[i].equals("M")) {
                posicionesEnemigos[index++] = i;
            }
        }
    
        for (int i = 0; i < index; i++) {
            int distancia = Math.abs(posicionesEnemigos[i] - jugadorPosicion);
            if (distancia <= 1 || (distancia % columnas == 0 && distancia <= columnas)) {
                return true;
            }
        }
    
        return false;
    }

    public int contarEnemigos() {
        int cantidadEnemigos = 0;
        for (String casilla : mapa) {
            if (casilla.equals("T") || casilla.equals("L") || casilla.equals("M")) {
                cantidadEnemigos++;
            }
        }
        return cantidadEnemigos;
    }

    public boolean jugadorCercaTerminal() {
        int jugadorPosicion = jugador.getPos();
        int[] posicionesTerminal = {186, 187, 188, 211, 213, 236, 237, 238};
    
        for (int posicion : posicionesTerminal) {
            if (jugadorPosicion == posicion) {
                return true;
            }
        }
    
        return false;
    }

    public void pelear(Jugador jugador, Enemigo enemigo,StringBuilder sb) {
        Scanner scanner = new Scanner(System.in);
        Random random = new Random();
    
        while (enemigo.getVida() > 0) {
            sb.append("\nElige dónde atacar:");
            sb.append("1. Torso");
            sb.append("2. Pecho");
            sb.append("3. Brazos");
            sb.append("4. Cabeza");
            int opcion = scanner.nextInt();
            
         float precision = random.nextFloat();
            
         int dano = 0;
            switch (opcion) {
                case 1:
                    /*if (precision < jugador.getArma().getPrecision() * enemigo.getProb_torso()) {
                       dano = jugador.getArma().calcularDano(precision);
                    }
                    break;
                case 2:
                    if (precision < jugador.getArma().getPrecision() * enemigo.getProb_pecho()) {
                        dano = jugador.getArma().calcularDano(precision);
                    }
                    break;
               case 3:
                    if (precision < jugador.getArma().getPrecision() * enemigo.getProb_brazos()) {
                    dano = jugador.getArma().calcularDano(precision);
                    }
                    break;
                case 4:
                    if (precision < jugador.getArma().getPrecision() * enemigo.getProb_cabeza()) {
                        dano = jugador.getArma().calcularDano(precision);
                    }*/
                    break;
            }
            enemigo.recibirDano(dano);
            
            if (dano > 0) {
                sb.append("¡Has infligido " ).append(dano).append("puntos de daño!");
            } else {
                sb.append("¡Has fallado el ataque!");
            }
        
            // Si el enemigo sigue vivo ataca
           if (enemigo.getVida() > 0) {
                // Por terminar
            }
        }
    
        sb.append("¡Has derrotado al enemigo!");
    }

    public void comprarVida() {
        terminal.comprarVida(jugador);
    }

    public void comprarEnergia() {
        terminal.comprarEnergia(jugador);
    }

    public void comprarArma(int indice) {
        terminal.comprarArma(jugador, indice);
    }
}