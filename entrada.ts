declare let listaExterna: number[];
type Codigo = string | number;
interface Persona {
	nombre: string;
	edad: number;
}
enum Estado {
	Pendiente,
	Hecho
}
{
	let edad: number = 25;
	let contador: number = 0;
	let total: number = 0;
	let promedio: number = 0;
	const nombre: string = 'Ana';
	let activo: boolean = true;
	let numeros: number[] = [10, 20, 30, 40, 50];
	let indice: number = 0;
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

