<?php

if (!isset($_SESSION['uname'])) {

    echo "<script>alert('Please Login');window.location.assign('index.php'); </script>";
    exit();

}
