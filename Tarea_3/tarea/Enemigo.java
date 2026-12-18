
abstract class Enemigo implements Visible {
    protected int vida;
    protected int atk;
    protected float prob_torso;
    protected float prob_piernas;
    protected float prob_brazos;
    protected float prob_cabeza;
    protected int pos;

    public Enemigo(int vida, int atk, float prob_torso, float prob_piernas, float prob_brazos, float prob_cabeza) {
        this.vida = vida;
        this.atk = atk;
        this.prob_torso = prob_torso;
        this.prob_piernas = prob_piernas;
        this.prob_brazos = prob_brazos;
        this.prob_cabeza = prob_cabeza;
        this.pos = -1; // Inicializamos la posición como -1, indicando que no está en el mapa
    }

    public int getVida() {
        return vida;
    }
    
    public float getProb_torso() {
        return prob_torso;
    }

    public float getProb_piernas() {
        return prob_piernas;
    }

    public float getProb_brazos() {
        return prob_brazos;
    }

    public float getProb_cabeza() {
        return prob_cabeza;
    }

    public void recibirDano(int dmg) {
        vida -= dmg;
    }
}