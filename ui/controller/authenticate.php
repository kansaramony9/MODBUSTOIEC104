<?php

$db = new MyDB_IEC104();

$sessionId = session_id();

$active = $db->querySingle("SELECT * FROM active_user", true);

$sessionTimeout = 1 * 60; // 1 minutes in seconds

if (!$active || $active['session_id'] !== $sessionId) {
    session_destroy();
    echo "<script>
            alert('You have been logged out because another user logged in.');
            window.location.href = 'index.php';
          </script>";
    exit;
} 
// elseif (time() - $active['login_time'] > $timeout) {
//     // Session timed out
//     $db->exec("DELETE FROM active_user WHERE session_id = '$sessionId'");
//     session_destroy();
//     echo "<script>
//             alert('Session expired. Please log in again.');
//             window.location.href = 'index.php';
//           </script>";
//     exit;
// }

$lastActivity = $active['last_activity'];
$now = time();

if ($now - $lastActivity > $sessionTimeout) {
    // User idle for too long — log out
    $db->exec("DELETE FROM active_user WHERE session_id = '$sessionId'");
    session_destroy();
    echo "<script>alert('Session expired due to inactivity.'); window.location.href = 'index.php';</script>";
    exit;
}

// If still active, update last activity time
$db->exec("UPDATE active_user SET last_activity = $now WHERE session_id = '$sessionId'");

if (!isset($_SESSION['uname'])) {

    echo "<script>alert('Please Login');window.location.assign('index.php'); </script>";
    exit();

}

