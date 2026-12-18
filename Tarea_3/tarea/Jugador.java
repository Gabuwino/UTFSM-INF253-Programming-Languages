import java.util.List;
import java.util.Random;

class Jugador implements Visible {
    private int vida;
    private int energia;
    private List<Arma> armas;
    private int P_Points;
    private int pos;

    public Jugador(int vida, int energia, List<Arma> armas) {
        this.vida = vida;
        this.energia = energia;
        this.armas = armas;
        this.P_Points = 0;
        this.pos = -1;
    }

    public void recibirDano(int dmg) {
        vida -= dmg;
    }

    public float Disparar(Enemigo enemigo, Arma arma, char zonaAtacada) {
        Random random = new Random();
        float probabilidadAcierto = random.nextFloat();

        float probabilidadZonaAtacada;
        switch (zonaAtacada) {
            case 'T':
                probabilidadZonaAtacada = enemigo.prob_torso;
                break;
            case 'P':
                probabilidadZonaAtacada = enemigo.prob_piernas;
                break;
            case 'B':
                probabilidadZonaAtacada = enemigo.prob_brazos;
                break;
            case 'C':
                probabilidadZonaAtacada = enemigo.prob_cabeza;
                break;
            default:
                return 0.0f;}

        if (probabilidadAcierto < probabilidadZonaAtacada) {
            int dano = arma.calcularDano(probabilidadAcierto);
            enemigo.vida-=dano;
            return dano;
        } else {
            return 0.0f;
        }
    }

    public void agregarArma(Arma arma) {
        armas.add(arma);
    }

    public void incrementarVida(int cantidad) {
        vida += cantidad;
    }

    public void incrementarEnergia(int cantidad) {
        energia += cantidad;
    }

    @Override
    public char getRepresentation() {
        return 'J';
    }

    public int getPos() {
        return pos;
    }

    public void setPos(int pos) {
        this.pos = pos;
    }

    public int getVida() {
        return vida;
    }

    public void setVida(int vida) {
        this.vida = vida;
    }

    public int getP_Points() {
        return P_Points;
    }

    public void setP_Points(int p_Points) {
        this.P_Points = P_Points;
    }

    public int getEnergia() {
        return energia;
    }

    public void setEnergia(int energia) {
        this.energia = energia;
    }
}