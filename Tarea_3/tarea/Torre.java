class Torre extends Enemigo {
    public Torre() {
        super(60, 10, 0.7f, 0.5f, 0.3f, 0.1f);
    }

    @Override
    public char getRepresentation() {
        return 'T';
    }
}