<?php
ob_start();
session_start();
error_reporting(E_ALL & ~E_NOTICE & ~E_WARNING ^ E_DEPRECATED);
date_default_timezone_set('Asia/Kolkata');

include_once 'authenticate.php';
require_once 'ini.php';
require_once 'db_connection.php';
