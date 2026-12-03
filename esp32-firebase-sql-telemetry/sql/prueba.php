<?php
$hostname= "localhost";
$username= "root";
$password= "";
$database="sq1";
$conn = mysqli_connect($hostname,$username,$password,$database);
if(!$conn){
 die("coneccion fallida" . mysqli_connect_error());
} 
echo "Conexion exitosa <br>";

if(isset($_POST["posicion"]) && isset($_POST["leds"]) ){
 $p = $_POST["posicion"];
 $l = $_POST["leds"];


 $sql = "INSERT INTO sensor(posicion,leds) VALUES (".$p.",".$l.")";
 if(mysqli_query($conn, $sql)){
    echo "nuevo valor agregado";
 }else{
    echo "ERROR: ". $sql. "<br>" . mysqli_error($conn);
 }
}
?>
