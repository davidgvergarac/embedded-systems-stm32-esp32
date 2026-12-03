<?php 

$hostname= "localhost";
$username= "root";
$password= "";
$database="sq1";
$conexion= mysqli_connect($hostname,$username,$password,$database);

?>

<!DOCTYPE html>
<html>
<head>
    <title>Mostrar datos</title>
    <script src="https://ajax.googleapis.com/ajax/libs/jquery/3.5.1/jquery.min.js"></script>

    <script>
        // Función para enviar el dato usando AJAX
        function enviarDato() {
            var nuevoDato = $('#nuevoDato').val();  // Obtener el valor del campo de texto
            
            // Usar AJAX para enviar el dato sin recargar la página
            $.ajax({
                url: 'guardar.php',
                type: 'POST',
                data: { nuevoDato: nuevoDato },
                success: function(response) {
                    // Mostrar mensaje de éxito
                    alert('Dato enviado: ' + nuevoDato);
                    // Limpiar el campo de texto después de enviar el dato
                    $('#nuevoDato').val('');
                },
                error: function() {
                    alert('Error al enviar el dato.');
                }
            });
        }
    </script>
</head>
<body>

<!-- Formulario para enviar el dato -->
<form id="formulario">
    <label for="nuevoDato">Ingrese un nuevo dato:</label>
    <input type="text" id="nuevoDato" name="nuevoDato" required>
    <button type="button" onclick="enviarDato()">Enviar</button>
</form>

<br>

<!-- Tabla para mostrar los datos -->
<table border="1">
    <tr>
        <td>Dato</td>
        <td>Posición</td>
        <td>Leds</td>
        <td>Hora</td>
    </tr>

    <?php 
    $sql = "SELECT * from sensor";
    $result = mysqli_query($conexion, $sql);

    while($mostrar = mysqli_fetch_array($result)){
    ?>

    <tr>
        <td><?php echo $mostrar['Dato'] ?></td>
        <td><?php echo $mostrar['posicion'] ?></td>
        <td><?php echo $mostrar['Leds'] ?></td>
        <td><?php echo $mostrar['hora'] ?></td>
    </tr>

    <?php 
    }
    ?>
</table>

</body>
</html>
