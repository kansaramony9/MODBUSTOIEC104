<?php
header('X-Frame-Options: DENY');

require_once 'controller/checkLogin.php';

session_start();
$_SESSION['captcha'] = substr(str_shuffle("ABCDEFGHJKMNPQRSTUVWXYZ23456789"), 0, 5);



?>

<!DOCTYPE html>
<html>

<head>
  <meta charset="utf-8">
  <meta http-equiv="X-UA-Compatible" content="IE=edge">
  <title>iec104 | Log in</title>
  <!-- Tell the browser to be responsive to screen width -->
  <meta content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no" name="viewport">
  <!-- Bootstrap 3.3.7 -->
  <link rel="stylesheet" href="bower_components/bootstrap/dist/css/bootstrap.min.css">
  <!-- Font Awesome -->
  <link rel="stylesheet" href="bower_components/font-awesome/css/font-awesome.min.css">
  <!-- Ionicons -->
  <link rel="stylesheet" href="bower_components/Ionicons/css/ionicons.min.css">
  <!-- Theme style -->
  <link rel="stylesheet" href="dist/css/AdminLTE.min.css">


  <!-- HTML5 Shim and Respond.js IE8 support of HTML5 elements and media queries -->
  <!-- WARNING: Respond.js doesn't work if you view the page via file:// -->
  <!--[if lt IE 9]>
  <script src="https://oss.maxcdn.com/html5shiv/3.7.3/html5shiv.min.js"></script>
  <script src="https://oss.maxcdn.com/respond/1.4.2/respond.min.js"></script>
  <![endif]-->

  <!-- Google Font -->
  <link rel="stylesheet" href="dist/css/googlefont.css">
</head>

<body class="hold-transition login-page">
  <div class="login-box">

    <!-- /.login-logo -->
    <div class="login-box-body">
      <h3 style="margin-top:5px;margin-bottom:0px;">
        <center>Digital Reach</center>
      </h3><!-- <b><font color="teal">MSEDCL</b></font> -->

      <p class="login-box-msg" style="font-size:12px;margin-top:0px;padding: 0 5px 5px 5px;"><big>Iec104 <big></p>

      <form method="post" action="index.php">
        <div class="form-group has-feedback" style="margin-bottom: 5px;">
          <input type="text" class="form-control" placeholder="Username" name="uname">

        </div>
        <div class="form-group has-feedback" style="margin-bottom: 5px;">
          <input type="password" class="form-control" placeholder="Password" name="password" minlength="8" >


        </div>

        <div class="form-group" style="margin-bottom: 5px;">
          <!-- <label for="captcha">CAPTCHA</label> -->
          <canvas id="c" width="160" height="50"></canvas>
          <input type="hidden" id="captcha-value" value="<?php echo htmlspecialchars($_SESSION['captcha']); ?>">
          <input type="text" id="i" name="captcha" class="form-control" placeholder="Enter Captcha" name="uname" value="" required>
        </div>
        <div class="row">
          <!-- <div class="col-xs-4">
        </div>-->
          <!-- /.col -->
          <div class="col-xs-4">
            <button type="submit" class="btn btn-primary btn-block btn-flat">Sign In</button>
          </div>


          <!--<div class="col-xs-8">
		  <a data-toggle='modal' data-target='#modal-default_forgotpass' style='cursor: pointer;'>Forgot Password</a>
        </div>-->
          <!-- /.col -->
        </div>


      </form>
      <div id="error" style="color:red;">
            <?php if (isset($_SESSION["error"])) {echo "Username or password is invalid";}?>
          </div>


    </div>

    <!-- /.login-box-body -->
  </div>
  <!-- /.login-box -->

  <!-- jQuery 3 -->
  <script src="bower_components/jquery/dist/jquery.min.js"></script>
  <!-- Bootstrap 3.3.7 -->
  <script src="bower_components/bootstrap/dist/js/bootstrap.min.js"></script>
  <!-- iCheck -->
<script src="assets/js/captcha.js"></script>


</body>

</html>
