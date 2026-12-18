public class Escopeta extends Arma {
    public Escopeta() {
        super(50,0.7f,20);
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