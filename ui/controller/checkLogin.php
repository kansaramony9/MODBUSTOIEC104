<?php


require_once 'db_connection.php';


function getClientIP() {
    if (!empty($_SERVER['HTTP_CLIENT_IP'])) return $_SERVER['HTTP_CLIENT_IP'];
    if (!empty($_SERVER['HTTP_X_FORWARDED_FOR'])) return explode(',', $_SERVER['HTTP_X_FORWARDED_FOR'])[0];
    return $_SERVER['REMOTE_ADDR'] ?? 'UNKNOWN';
}

function incrementLoginAttempts($db, $localIP)
{
    $db1 = new MyDB_IEC104();
    if (!$db1) {
        echo $db1->lastErrorMsg();
    } else {
        // echo "Opened database successfully";
    }

    $t1 = time();

    // Log failed attempt
    $existing = $db1->querySingle("SELECT attempts FROM login_attempts WHERE ip_address = '$localIP'");

    if ($existing !== null) {
        $res = $db1->exec("UPDATE login_attempts SET attempts = attempts + 1, last_attempt = " . time() . " WHERE ip_address = '$localIP'");
    } else {
        $t2 = "INSERT INTO login_attempts (ip_address, attempts, last_attempt) VALUES ('$localIP', 1, " . time() . ")";
        $res = $db1->exec("INSERT INTO login_attempts (ip_address, attempts, last_attempt) VALUES ('$localIP', 1, " . time() . ")");
    }
}



$ip = getClientIP();
$maxAttempts = 5;
$blockMinutes = 1;

session_start();



// $_SESSION['captcha'] = substr(str_shuffle("ABCDEFGHJKMNPQRSTUVWXYZ23456789"), 0, 5);

//logout
if (isset($_GET['logout'])) {
    $lgo = $_GET['logout'];
    if ($lgo == "signout") {
        session_destroy();
        echo "<script>
                sessionStorage.clear();
            </script>";
        $_SESSION = array();
    }
}



error_reporting(E_ALL);
$db = new MyDB_IEC104();
if (!$db) {
    echo $db->lastErrorMsg();
} else {
    // echo "Opened database successfully";
}

// Check if this IP is blocked
$checkIP = $db->querySingle("SELECT * FROM login_attempts WHERE ip_address = '$ip'", true);

if ($checkIP) {
    $last = $checkIP['last_attempt'];
    $elapsed = time() - $last;

    if ($checkIP['attempts'] >= $maxAttempts) {
        if ($elapsed < ($blockMinutes * 60)) {
            echo "<script>alert('Too many failed attempts. Try again later.'); window.location.href='index.php';</script>";
            exit;
        } else {
            // Reset after block period
            $db->exec("DELETE FROM login_attempts WHERE ip_address = '$ip'");
        }
    }
}



//check user credentials
if (isset($_POST['uname'])) {
    if (isset($_POST['password'])) {
        if (!preg_match('/^(?=.*[a-z])(?=.*[A-Z])(?=.*\d)(?=.*[_@])[A-Za-z\d_@]{8,}$/', $_POST['password'])) {
            echo "<script>alert('Password must be at least 8 characters long and include at least one lowercase, one uppercase letter, one number, and one special character (_ or @).'); window.location.href='index.php';</script>";
            exit;
        }

        $userCaptcha = strtoupper(trim($_POST['captcha'] ?? ''));
        $actualCaptcha = strtoupper($_SESSION['captcha'] ?? '');

        if ($userCaptcha !== $actualCaptcha) {
            incrementLoginAttempts($db, $ip);
            echo "<script>alert('CAPTCHA incorrect'); window.location.href='index.php';</script>";
            exit;
        }

        $user = $_POST['uname'];
        $password = $_POST['password'];
        $sql = "SELECT * FROM users WHERE uname='" . $user . "' and password='" . $password . "'";
        $ret = $db->query($sql);

        /* Checking if query is executed */
        if (!$ret) {
          

            echo $ret->lastErrorMsg();
            
        } else {
            // echo "Opened database successfully";
        }

        $r = $ret->fetchArray(SQLITE3_ASSOC);
        $uname = $r['uname'];

        // echo "<script>console.log('hello');</script>";

        /* Checking if username & password is correct or not */
        if ($r['uname'] == $user) {
            if (isset($_SESSION['error'])) {
                unset($_SESSION["error"]);
            }

           

            $db->exec("DELETE FROM login_attempts WHERE ip_address = '$ip'");

            $sessionId = session_id();

            // Remove any currently active user
            $db->exec("DELETE FROM active_user");

            // Insert the new active user
            $db->exec("INSERT INTO active_user (uname, session_id, login_time, last_activity)
            VALUES ('$uname', '$sessionId', ". time().", ".  time() .")");

            $_SESSION['entry'] = "iec104";
            $_SESSION["uname"] = $uname;

            // echo "123";
            //header('Location:home.php');
            echo "<script>
                    sessionStorage.setItem('sessionID', '111');
                    location.href = 'home.php';
                </script>";

        } else {
            /* If wrong username or password then handle here....*/

            incrementLoginAttempts($db, $ip);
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
else{
     session_destroy();
        echo "<script>
                sessionStorage.clear();
            </script>";
        $_SESSION = array();
}

?>
<!-- <script>
    sessionStorage.setItem("name", "123");

    console.log(sessionStorage.getItem("name"));
    sessionStorage.setItem("sessionID", document.cookie.split("=")[1]);
    if(sessionStorage.getItem("name")){
         alert('redirecting');

        location.href = 'home.php';
    }
</script> -->
