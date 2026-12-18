import java.util.ArrayList;
import java.util.List;

class Terminal {
    private List<Arma> armas_disponibles;

    public Terminal() {
        armas_disponibles = new ArrayList<>();
        armas_disponibles.add(new Escopeta());
        armas_disponibles.add(new Espada());
    }

    public void comprarVida(Jugador jugador) {
        if (jugador.getP_Points() >= 10) {
            jugador.setVida(jugador.getVida() + 10);
            jugador.setP_Points(jugador.getP_Points() - 10);
        } else {
            System.out.println("No tienes suficientes puntos para comprar vida.");
        }
    }

    public void comprarEnergia(Jugador jugador) {
        if (jugador.getP_Points() >= 5) {
            jugador.setEnergia(jugador.getEnergia() + 10);
            jugador.setP_Points(jugador.getP_Points() - 5);
        } else {
            System.out.println("No tienes suficientes puntos para comprar energía.");
        }
    }

    public void agregarOpcionesCompra(StringBuilder sb) {
        sb.append("\n¡Estás en la terminal!\n1. Comprar vida (10 Pts)\n2. Comprar energía (5 Pts)");
        List<Arma> armas = armas_disponibles;
        for (int i = 0; i < armas.size(); i++) {
            Arma arma = armas.get(i);
            sb.append("\n").append(i + 3).append(". Comprar ").append(arma.getClass().getSimpleName()).append(" (").append(arma.getPrecio()).append(" Pts)");
        }
    }

    public void comprarArma(Jugador jugador, int indice) {
        if (indice >= 0 && indice < armas_disponibles.size()) {
            Arma arma = armas_disponibles.get(indice);
            int precio = arma.getPrecio();
            if (jugador.getP_Points() >= precio) {
                // Realizar la compra del arma
                jugador.agregarArma(arma); // Método ficticio para agregar el arma al jugador
                jugador.setP_Points(jugador.getP_Points() - precio);
            } else {
                System.out.println("No tienes suficientes puntos para comprar este arma.");
            }
        }
    }
}