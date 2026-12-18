abstract class Arma {
    protected int dano;
    protected float precision;
    protected int precio;

    public Arma(int dano, float precision, int precio) {
        this.dano = dano;
        this.precision = precision;
        this.precio = precio;
    }

    public int getPrecio() {
        return precio;
    }

    public abstract int calcularDano(float prob_hit);
}