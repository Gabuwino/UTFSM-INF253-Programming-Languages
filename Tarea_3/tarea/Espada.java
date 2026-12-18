public class Espada extends Arma {
    public Espada() {
        super(20,0.9f,15);
    }

    @Override
    public int calcularDano(float prob_hit) {
        if (prob_hit < this.precision) {
            return this.dano;
        } else {
            return 0;
        }
    }
}