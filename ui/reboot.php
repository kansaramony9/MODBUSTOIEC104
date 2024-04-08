<?php
require_once 'controller/init.php';
require_once 'functions.php';

if (isset($_POST) && !empty($_POST['ajaxCall'])) {

    //if ajax call to reboot device
    if (strtolower($_POST['ajaxCall']) === "reboot") // you can write the variable name same as input name idas input in form element.
    {

        $result = rebootDevice(); //updates network configuration
    }

    echo $result;

    exit(); //returns the response to the ajax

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
			<div class="col-md-4">
			</div>
			<div class="col-md-3">
				<div class="box box-info">

					<div class="box-body table-responsive">


						<h4 class="alert alert-info alert-dismissible"><i class=" icon fa fa-info"></i>Do you want to
							reboot device?</h4>


						<center>
							<a class="btn btn-block btn-success btn-lg" style="width: 50%;" id="rebootbtn"><i
									class="icon fa fa-refresh"></i> Reboot</a>&nbsp;
						</center>
						<!--
					</div>
				</div> -->
					</div>
				</div>
			</div>
		</div>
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
	$('#rebootbtn').on("click", function () {
		if (confirm("Are you sure?")) {
			$.ajax({
				type: 'post',
				data: {
					"ajaxCall": "reboot"
				},
				success: function (result) {
					// console.log(result)
					alert('rebooted');


				},
			})
		}
	});
</script>




</html>