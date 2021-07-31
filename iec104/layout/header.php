<?php
require_once 'controller/deviceSummaryController.php';

$deviceName = getDeviceDetails()->devicename;
// $pageName = explode(".php", basename($_SERVER['PHP_SELF'])[0]);

?>

<!DOCTYPE html>

<head>


	<meta http-equiv="Content-Type" content="text/html; charset=utf-8" />
	<meta http-equiv="X-UA-Compatible" content="IE=8">
	<title><?php echo $page_title; ?></title>
	<meta content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no" name="viewport">
	<link rel="stylesheet" href="bower_components/bootstrap/dist/css/bootstrap.min.css">
	<link rel="stylesheet" href="bower_components/font-awesome/css/font-awesome.min.css">
	<link rel="stylesheet" href="bower_components/Ionicons/css/ionicons.min.css">
	<link rel="stylesheet" href="plugins/bootstrap-slider/slider.css">
	<link rel="stylesheet" href="dist/css/AdminLTE.min.css">

	<link rel="stylesheet" href="dist/css/skins/_all-skins.min.css">
	<link rel="stylesheet" href="dist/css/googlefont.css">

	<link rel="icon" type="image/png" href="dist/img/DR_PNG.png" />

	<!-- Select2 -->
	<link rel="stylesheet" href="plugins/select2/css/select2.min.css">
	
	<script src="dist/js/jquery.min.js"></script>


	<script src="bower_components/bootstrap/dist/js/bootstrap.min.js"></script>
	<script src="dist/js/adminlte.min.js"></script>
	<script src="plugins/bootstrap-slider/bootstrap-slider.js"></script>

	<script src="dist/js/jquery.dataTables.min.js"></script>
	<script src="dist/js/datatables.jquery.js"></script>
	<link rel="stylesheet" href="dist/css/jquery.dataTables.min.css">

	<link rel="stylesheet" type="text/css" href="dist/css/jquery.feedback_me.css">
	<link rel="stylesheet" href="assets/css/core.css">
	<script type="text/javascript" src="dist/js/jquery.feedback_me.js"></script>
	<link rel="stylesheet" href="plugins/timepicker/bootstrap-timepicker.min.css" />
	<script src="plugins/timepicker/bootstrap-timepicker.min.js"></script>
	<link rel="stylesheet" href="bower_components/bootstrap-datepicker/dist/css/bootstrap-datepicker.min.css" />
	<script src="bower_components/bootstrap-datepicker/dist/js/bootstrap-datepicker.min.js"></script>

	<!--waiting dialog-->
	<script type="text/javascript" src="dist/js/progbar.js"></script>


	<!-- Bootstrap Switch -->
	<link href="plugins/bootstrap-switch/css/bootstrap-toggle.min.css" rel="stylesheet">
	<script src="plugins/bootstrap-switch/js/bootstrap-toggle.min.js"></script>
	<script src="assets/js/authenticate.js"></script>

	<script src="plugins/select2/js/select2.full.min.js"></script>

	<script>
		$(function () {

			//Initialize Select2 Elements
			$('.select2').select2()

			$('form').on('focus', 'input[type=number]', function (e) {
				$(this).on('wheel.disableScroll', function (e) {
					e.preventDefault()
				})
			})
			$(function () {
				pageName = $("li.active > a > span")[0].innerHTML
				pageTitle = "<?php echo $deviceName; ?> "+ " | "+ pageName
				console.log(pageTitle)
				$(document).prop('title', pageTitle);
			})
		})
	</script>
	<script>
		$(function () {
			$('form').on('focus', 'input[type=number]', function (e) {
				$(this).on('wheel.disableScroll', function (e) {
					e.preventDefault()
				})
			})
			$(function () {
				pageName = $("li.active > a > span")[0].innerHTML
				pageTitle = "<?php echo $deviceName; ?> "+ " | "+ pageName
				console.log(pageTitle)
				$(document).prop('title', pageTitle);
			})
		})
	</script>
</head>
<html>

<body class="hold-transition skin-blue sidebar-mini">
	<div class="wrapper">
		<header class="main-header">

			<!-- Logo -->
			<a href=" " class="logo">
				<!-- mini logo for sidebar mini 50x50 pixels -->
				<span class="logo-mini"><b>D</b>R</span>
				<!-- logo for regular state and mobile devices -->
				<span class="logo-lg"><b>IEC104</b></span>

			</a>

			<!-- Header Navbar: style can be found in header.less -->
			<nav class="navbar navbar-static-top">
				<!-- Sidebar toggle button-->
				<a href="#" class="sidebar-toggle" data-toggle="push-menu" role="button">
					<span class="sr-only">Toggle navigation</span><b>&nbsp;&nbsp;Digital Reach Pvt Ltd</b>

				</a>

				<!-- Navbar Right Menu -->
				<div class="navbar-custom-menu">
					<ul class="nav navbar-nav">
						<li class="dropdown user user-menu">
							<a href="index.php?logout=signout" id="signout"><i class="fa fa-power-off"></i></a>



						</li>

						<!--<li>
            <a href="#" data-toggle="control-sidebar"><i class="fa fa-gears"></i></a>
          </li>-->
					</ul>
				</div>

			</nav>
		</header>
		<!-- Main Sidebar Container -->
		<?php include "layout/sidebar.php";?>