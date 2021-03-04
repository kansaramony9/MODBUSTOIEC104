<?php
require_once 'db_connection.php';
session_start();

error_reporting(E_ALL);
$db = new MyDB_IEC104();
if (!$db) {
    echo $db->lastErrorMsg();
} else {
    // echo "Opened database successfully";
}

//logout
if (isset($_GET['logout'])) {
    $lgo = $_GET['logout'];
    if ($lgo == "tatabye") {
        session_destroy();

    }
}

//check user credentials
if (isset($_POST['uname'])) {
    if (isset($_POST['password'])) {

        $user = $_POST['uname'];
        $password = $_POST['password'];
        $sql = "SELECT * FROM users WHERE uname='" . $user . "' and password='" . $password . "'";
        $ret = $db->query($sql);
        if (!$ret) {
            echo $ret->lastErrorMsg();
        } else {
            // echo "Opened database successfully";
        }

        $r = $ret->fetchArray(SQLITE3_ASSOC);
        $uname = $r['uname'];

        // echo "<script>console.log('hello');</script>";
        if ($r['uname'] == $user) {
            if (isset($_SESSION['error'])) {
                unset($_SESSION["error"]);
            }

            $_SESSION['entry'] = "iec104";
            $_SESSION["uname"] = $uname;
            // echo "123";
            header('Location:home.php');

        } else {

            // echo "<script>
            //         alert('failed');
            // //         window.location.assign('index.php');
            //     </script>";

            // echo "<script>
            // alert('failed');
            //  </script>";

            $_SESSION["error"] = "error";

            // header("Location:index.php");
        }
    }
}
