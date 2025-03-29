<?php
require_once 'controller/init.php';
require_once 'controller/deviceSummaryController.php';

require_once 'functions.php';

$deviceName = getDeviceDetails()->devicename;

/* Ajax Calls handling */

if (isset($_POST) && !empty($_POST['ajaxCallDeviceName'])) {

    if (strtolower($_POST['ajaxCallDeviceName']) === "edit") // you can write the variable name same as input in form element.
    {
        $deviceName = $_POST['dname'];

        $result = updateDeviceName($deviceName);

        $_POST = array();

        echo $result;
        exit(); //returns the response to the ajax

    }
}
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
						<h3 class="box-title">Device Name</h3>
					</div>
					<div class="box-body">
						<div class="row">
							<div class="col-md-6">
								<div class="box-body table-responsive">
									<form id="deviceNameForm" method="post">
										<table class="table table-bordered table-striped" id="example3">
											<tr>
												<th>Device Name</th>
												<td><input type="text" name="dname" value="<?php echo $deviceName; ?>"
														id="devicename" maxlength="20" required /></td>
												<td><button class="btn btn-block btn-success"
														type="submit">Submit</button></td>
											</tr>
										</table>
									</form>
									</br>
									<p>
										<font color="red">* Please, use only letters, numbers and this special character
											'_' upto 20 characters.</font>
									</p>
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
<script src="assets/js/system.js"></script>






</html>