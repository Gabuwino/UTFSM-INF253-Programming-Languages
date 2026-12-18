class Lancero extends Enemigo {
    public Lancero() {
        super(30, 15, 0.6f, 0.5f, 0.4f, 0.1f);
    }

    @Override
    public char getRepresentation() {
        return 'L';
    }
}