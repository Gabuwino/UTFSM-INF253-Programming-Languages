class Mutante extends Enemigo {
    public Mutante() {
        super(150, 5, 0.9f, 0.7f, 0.5f, 0.3f);
    }

    @Override
    public char getRepresentation() {
        return 'M';
    }
}
