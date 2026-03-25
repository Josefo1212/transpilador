{
    let edad = 25;
    let contador = 0;
    let total = 0;
    let promedio = 0;
    const nombre = 'Ana';
    let activo = true;
    let numeros = [10, 20, 30, 40, 50];
    let indice = 0;
    while (indice < 5) {
        total = total + numeros[indice];
        indice = indice + 1;
    }
    promedio = total / 5;
    if (promedio > 25) {
        activo = true;
    } else {
        activo = false;
    }
    contador = contador + 1;
    edad = edad + contador;
}

