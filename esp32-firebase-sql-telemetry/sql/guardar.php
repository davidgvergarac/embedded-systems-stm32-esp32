<?php
$archivo = 'datos.txt';

// Si se recibe un dato a través de POST, se guarda en el archivo
if (isset($_POST['nuevoDato'])) {
    $dato = $_POST['nuevoDato'];
    
    // Abrir o crear el archivo de texto donde se almacenarán los datos
    $file = fopen($archivo, 'a'); // 'a' es para abrir el archivo en modo escritura al final
    
    // Escribir el nuevo dato en el archivo
    fwrite($file, $dato . "\n");
    
    // Cerrar el archivo
    fclose($file);
    
    // Confirmar que se guardó el dato
    echo "Dato guardado con éxito.";
}

// Si se accede al archivo mediante una solicitud GET (como desde la ESP32), devolver el último dato
if ($_SERVER['REQUEST_METHOD'] === 'GET') {
    if (file_exists($archivo)) {
        // Leer todo el contenido del archivo y extraer el último dato
        $datos = file($archivo, FILE_IGNORE_NEW_LINES | FILE_SKIP_EMPTY_LINES);
        $ultimoDato = end($datos); // Obtener el último dato
        
        // Devolver el último dato
        echo $ultimoDato;
    } else {
        echo "No hay datos guardados.";
    }
}
?>
