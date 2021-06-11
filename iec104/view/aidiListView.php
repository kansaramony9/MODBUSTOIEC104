<?php
$th3 = "<tr><th>Row Id</th><th>Channel</th><th>Type</th><th>Description</th><th>GPIO No</th><th>Action</th></tr>";

$tr3 = "<tr>";
if (empty($deviceList)) {
    $tr3 = '';
}
foreach ($aidi_List as $rowid => $aidi) {

    $gpioNo = ' <span class="badge badge-secondary">Not Available</span>';
    $type = $aidi['type'];
    if (isset($aidi['gpio_no']) && $aidi['gpio_no'] != -1) {
        $gpioNo = $aidi['gpio_no'];
        $type = ' <span class="badge badge-secondary">Not Available</span>';

    }
    // if (((int) $aidi['rowid']) > 4) {
    //     $tr3 .= "<td>" . $aidi['rowid'] . "</td><td>" . $aidi['channel'] . "</td><td>" . $aidi['type'] . "</td><td>" . $aidi['description'] . "</td><td></td>";
    //     $tr3 .= "</tr>";
    // } else {
    $tr3 .= "<td>" . $aidi['rowid'] . "</td><td>" . $aidi['channel'] . "</td><td>" . $type . "</td><td>" . $aidi['description'] . "</td><td>" . $gpioNo . "</td>
	<td><a  title='Edit' data-toggle='modal' data-target='#editaidiModal' data-backdrop='static' data-keyboard='false'  style='cursor: pointer;' onclick='getaidiDetails(\"" . $aidi['rowid'] . "\")' >

                         <i class='fa fa-edit' ></i></a>&nbsp;&nbsp;
						 </td>";
    $tr3 .= "</tr>";
    // }

}
$tblView = "<table id='example2' class='table table-bordered table-striped'
												width='100%'>
												<thead> " . $th3 . "</thead>
												<tbody> " . $tr3 . "</tbody>
											</table>";
