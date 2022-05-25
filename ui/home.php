<?php
require_once 'controller/init.php';
require_once 'functions.php';
require_once 'controller/deviceSummaryController.php';

$uptime = getUptime();
$systemTime = getSystemTime();
$ramUsage = getRamUsage();
$memoryUsage = getMemoryUsage();
$cpuUsage = getCPUUsage();
$deviceDetails = getDeviceDetails();

?>
<!DOCTYPE html>

<!-- Header -->
<?php include "layout/header.php";?>

<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


	<!-- Main content -->
	<section class="content">
		<div class="row">
			<div class="col-md-12">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">System Information</h3>
					</div>
					<div class="box-body">
						<div class="row">
							<div class="col-md-6">
								<div class="box-body table-responsive">
									<table class="table table-bordered table-striped" id="example1">
										<tr>
											<th>Device Name</th>
											<td id="devicename"><?php echo $deviceDetails->devicename; ?></td>
										</tr>
										<tr>
											<th>Device Serial Number</th>
											<td id="dserialno"><?php echo $deviceDetails->deviceserialno; ?></td>
										</tr>
										<tr>
											<th>Software Version</th>
											<td id="softversion"><?php echo $deviceDetails->softwareversion; ?></td>
										</tr>
									</table>
								</div>
							</div>
							<div class="col-md-6">
								<div class="box-body table-responsive">
									<table class="table table-bordered table-striped" id="example2">
										<tr>
											<th>Up Time</th>
											<td id="uptime"><?php echo $uptime; ?></td>
										</tr>
										<tr>
											<th>System Time</th>
											<td id="systemtime"><?php echo $systemTime; ?></td>
										</tr>
										<!--<tr><th>Board Temperature</th><td id="boardtemp"></td></tr>-->
									</table>
								</div>
							</div>
						</div>
						<!--Device Usage-->
						<div class="row">
							<div class="col-md-6">
								<div class="box-body table-responsive">
									<table class="table table-bordered table-striped" id="example1">
										<tr>
											<th>RAM Usage (%)</th>
											<td id="ramuse"><?php echo $ramUsage; ?></td>
										</tr>
										<tr>
											<th>CPU Usage (%)</th>
											<td id="cpuuse"><?php echo $cpuUsage; ?></td>
										</tr>
										<tr>
											<th>Memory Usage</th>
											<td id="memuse"><?php echo $memoryUsage; ?></td>
										</tr>
									</table>
								</div>
							</div>
						</div>
					</div>
				</div>
			</div>
		</div>
		<!-- <div class="row">
			<form id="networkForm" method="post">

			</form>
		</div> -->

	</section>
	<!-- /.content -->
</div>
<!-- /.content-wrapper -->
<!-- Modals -->

<?php include 'layout/footer.php';?>

<?php
include 'scrollupp.php';
?>





</html>