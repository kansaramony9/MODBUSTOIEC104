<?php
// echo '<script src="assets/js/authenticate.js"></script>';
if (!isset($_SESSION['uname'])) {

    echo "<script>alert('Please Login');window.location.assign('index.php'); </script>";
    exit();
}
//"PHPSESSID=7t9n2g1shr7b7crfgc1js51h15"
//"PHPSESSID=7t9n2g1shr7b7crfgc1js51h15"
