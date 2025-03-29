<?php
require_once 'controller/init.php';
require_once 'controller/systemTimeController.php';

require_once 'functions.php';

/* Ajax Calls handling */
if (isset($_POST) && !empty($_POST['ajaxCallSystemTime'])) {

    //updates time zone
    if (strtolower($_POST['ajaxCallSystemTime']) === "edittimezone") {
        $timezone = $_POST['timezone'];

        $result = updateTimeZone($timezone);

        $_POST = array();

    } else if (strtolower($_POST['ajaxCallSystemTime']) === "editntp") // updates ntp status on enable/disable
    {
        $ntpStatus = $_POST['status'];

        $result = updateNTPStatus($ntpStatus);

        $_POST = array();

    } else if (strtolower($_POST['ajaxCallSystemTime']) === "setsystemtime") // updates ntp status on enable/disable
    {
        $ntpStatus = $_POST['ntpStatus'];
        $systemTimeStamp = $_POST['systemTimeStamp'];
        $result1 = updateNTPStatus($ntpStatus);
        $result2 = setSystemTime($systemTimeStamp);
        $result3 = setHardwareClock();
        $result = "success";
        if ($result1 !== "success") {
            $result = "Could not update ntp status while updating system time ";
        } else if ($result2 !== "success") {
            $result = "Could not update system time";
        } else if ($result3 !== "success") {
            $result = "Could not update hardware clock while updating system time ";
        }
        $_POST = array();
    }
    echo $result;
    exit(); //returns the response to the ajax
}
?>
<!DOCTYPE html>

<!-- Header -->
<?php include "layout/header.php";?>
<style>


</style>
<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


	<!-- Main content -->
	<section class="content">

		<!-------------NTP Enable Disable---------------->

		<div class="row">
			<div class="col">
				<!-- <div class="box">
				<div class="box-body"> -->

				<div class="">
					<div class="table-responsive">
						<div class="col-md-1">
							<table class="table table-striped" id="">
								<tr>
									<th class=".table-responsive-sm">
										<h4><b>NTP</b></h4>
										</td>
									</th>
									<td>

									</td>
									<td><input type="checkbox" id="ntpSwitch" checked data-toggle="toggle"
											data-onstyle="success" data-offstyle="danger"></td>
								</tr>
							</table>
						</div>
					</div>
				</div>
				<!-- </div> -->
			</div>
		</div>


		<!-------------Set time zone---------------->
		<div class="box">
			<div class="box-header with-border">
				<h3 class="box-title">Select Time Zone</h3>
			</div>
			<div class="box-body">
				<div class="row">
					<div class="col-md-12">
						<div class="box-body table-responsive">
							<div class="col-md-12">
								<table class="table table-bordered table-striped" id="example1">
									<tr>
										<th>Select Zone</th>
										<td>
											<select name="timezone" id="timezone" style="cursor:pointer">
												<option value="Africa/Cairo">Africa/Cairo</option>
												<option value="America/Anchorage">America/Anchorage</option>
												<option value="America/Caracas">America/Caracas</option>
												<option value="America/Chicago">America/Chicago</option>
												<option value="America/Denver">America/Denver</option>
												<option value="America/Los_Angeles">America/Los_Angeles</option>
												<option value="America/New_York">America/New_York</option>
												<option value="America/Sao_Paulo">America/Sao_Paulo</option>
												<option value="Asia/Dhaka">Asia/Dhaka</option>
												<option value="Asia/Dubai">Asia/Dubai</option>
												<option value="Asia/Hong_Kong">Asia/Hong_Kong</option>
												<option value="Asia/Karachi">Asia/Karachi</option>
												<option value="Asia/Kolkata">Asia/Kolkata</option>
												<option value="Asia/Tokyo">Asia/Tokyo</option>
												<option value="Australia/Adelaide">Australia/Adelaide</option>
												<option value="Australia/Brisbane">Australia/Brisbane</option>
												<option value="Australia/Darwin">Australia/Darwin</option>
												<option value="Australia/Sydney">Australia/Sydney</option>
												<option value="CET">CET</option>
												<option value="CST6CDT">CST6CDT</option>
												<option value="EET">EET</option>
												<option value="EST">EST</option>
												<option value="EST5EDT">EST5EDT</option>
												<option value="Etc/GMT">Etc/GMT</option>
												<option value="Etc/GMT0">Etc/GMT0</option>
												<option value="Etc/GMT-0">Etc/GMT-0</option>
												<option value="Etc/GMT+0">Etc/GMT+0</option>
												<option value="Etc/GMT-1">Etc/GMT-1</option>
												<option value="Etc/GMT+1">Etc/GMT+1</option>
												<option value="Etc/GMT-10">Etc/GMT-10</option>
												<option value="Etc/GMT+10">Etc/GMT+10</option>
												<option value="Etc/GMT-11">Etc/GMT-11</option>
												<option value="Etc/GMT+11">Etc/GMT+11</option>
												<option value="Etc/GMT-12">Etc/GMT-12</option>
												<option value="Etc/GMT+12">Etc/GMT+12</option>
												<option value="Etc/GMT-13">Etc/GMT-13</option>
												<option value="Etc/GMT-14">Etc/GMT-14</option>
												<option value="Etc/GMT-2">Etc/GMT-2</option>
												<option value="Etc/GMT+2">Etc/GMT+2</option>
												<option value="Etc/GMT-3">Etc/GMT-3</option>
												<option value="Etc/GMT+3">Etc/GMT+3</option>
												<option value="Etc/GMT-4">Etc/GMT-4</option>
												<option value="Etc/GMT+4">Etc/GMT+4</option>
												<option value="Etc/GMT-5">Etc/GMT-5</option>
												<option value="Etc/GMT+5">Etc/GMT+5</option>
												<option value="Etc/GMT-6">Etc/GMT-6</option>
												<option value="Etc/GMT+6">Etc/GMT+6</option>
												<option value="Etc/GMT-7">Etc/GMT-7</option>
												<option value="Etc/GMT+7">Etc/GMT+7</option>
												<option value="Etc/GMT-8">Etc/GMT-8</option>
												<option value="Etc/+8">Etc/GMT+8</option>
												<option value="Etc/GMT-9">Etc/GMT-9</option>
												<option value="Etc/GMT+9">Etc/GMT+9</option>
												<option value="Etc/Greenwich">Etc/Greenwich</option>
												<option value="Etc/UCT">Etc/UCT</option>
												<option value="Etc/Universal">Etc/Universal</option>
												<option value="Etc/UTC">Etc/UTC</option>
												<option value="Etc/Zulu">Etc/Zulu</option>
												<option value="Europe/London">Europe/London</option>
												<option value="Europe/Moscow">Europe/Moscow</option>
												<option value="Europe/Paris">Europe/Paris</option>
												<option value="GB">GB</option>
												<option value="GMT">GMT</option>
												<option value="GMT0">GMT0</option>
												<option value="GMT-0">GMT-0</option>
												<option value="GMT+0">GMT+0</option>
												<option value="Greenwich">Greenwich</option>
												<option value="HST">HST</option>
												<option value="MET">MET</option>
												<option value="MST">MST</option>
												<option value="MST7MDT">MST7MDT</option>
												<option value="NZ">NZ</option>
												<option value="NZ-CHAT">NZ-CHAT</option>
												<option value="Pacific/Honolulu">Pacific/Honolulu</option>
												<option value="PRC">PRC</option>
												<option value="PST8PDT">PST8PDT</option>
												<option value="ROC">ROC</option>
												<option value="ROK">ROK</option>
												<option value="UCT">UCT</option>
												<option value="Universal">Universal</option>
												<option value="UTC">UTC</option>
												<option value="WET">WET</option>
												<option value="W-SU">W-SU</option>
												<option value="Zulu">Zulu</option>

											</select>
										</td>
										<td><button class="btn btn-block btn-success btn-md" type="submit"
												id="timeZoneSaveButton">Save</button></td>
									</tr>
								</table>
							</div>
						</div>
					</div>
				</div>
			</div>
		</div>
		<!--------------Time and Date Setup--------------->
		<div class="box">
			<div class="box-header with-border">
				<h3 class="box-title">Time and Date Setup</h3>
			</div>
			<div class="box-body">
				<div class="row">
					<div class="col-md-12">
						<div class="box-body table-responsive">
							<h4 class="box-title">Manual<span id="ntpmsg">(First disable NTP to enter manual time and
									date.)</span></h4>
							<div class="col-md-6">
								<form id="setMnuallySystemTimeForm" method="post">
								<table width="50%" class="table table-bordered table-striped" id="example2">
									<tr>
										<th>New Time(hh:mm:ss):</th>
										<td><input type="text" class="form-control timepicker0" name="ntime" value=""
												id="manualSystemTime" required disabled></td>
									</tr>
									<tr>
										<th>New Date(yyyy-mm-dd):</th>
										<td><input type="text" class='form-control timepickerdate' name="ndate" value=""
												id="manualSystemDate" required disabled></td>
									</tr>
								</table>
								<div class="col-md-3">
									<center><button class="btn btn-block btn-success btn-md" type="submit" id="apply"
											disabled>Submit</button></center>
								</div>
								<div class="col-md-3">
									<center><input type="reset" class="btn btn-block btn-success btn-md" id="cancel"
											 disabled/></center>

								</div>
								</form>
							</div>
						</div>
					</div>
					<div class="col-md-12">
						<div class="box-body table-responsive">
							<div class="col-md-6">

								<table width="50%" class="table table-bordered table-striped" id="example2">
									<tr>
										<td><button class="btn btn-block btn-success btn-md" id="copysystemtime"
												disabled>copy system time and
												setting</button>
										</td>
										<form id="setSameAsSystimeForm" method="post">
											<td><input type="text" name="timeField" value="" id="mnewt"
													style="cursor:none;" class="data-readonly" required></td>
											<td><button class="btn btn-block btn-success btn-md" type="submit"
													id="autotime" disabled>Submit</button></td>
										</form>

									</tr>
								</table>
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

<script>
	$("#timezone").val("<?php echo getTimeZone(); ?>");
	$("#ntpSwitch").prop("checked", <?php echo getNTPStatusForIMX7ULL(); ?> );
	$(".data-readonly").keydown(function (e) {
		e.preventDefault();
	});
</script>

<script src="assets/js/system.js"></script>


</html>