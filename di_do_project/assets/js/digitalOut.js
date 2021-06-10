//reloads table on modal submit
function refreshTable(modalID, tableHTMLDivID, tableID, tableHTML) {
    modalID !== '' && $('#' + modalID).modal('hide')

    // $('#' + tableHTMLDivID).empty()
    $('#' + tableHTMLDivID).html(tableHTML)

    $('#' + tableID + ' #gpioToggle').bootstrapToggle()
    setDatatableProperty(tableID)
}

function setDatatableProperty(id) {
    var tbody = $('#' + id + ' tbody')

    // if () {
    //     $('#example2').DataTable({ data: [] })
    //     return
    // }
    tbody.children().length === 0
        ? $('#' + id).DataTable({ data: [], paging: true })
        : $('#' + id).DataTable({ paging: true })
}

//clears form input values on modal hide or form submit for multiple modal selectors
$('#modbusDeviceAddModal, #addMapModal, #editMapModal').on(
    'hidden.bs.modal',
    function (data) {
        $(this).find('form')[0].reset() // finds form element from modal and resets
    }
)

$('window').on('load', function () {
    $('#doubleTypeRow').hide() //disabling Double-point selection on first page load for"Add Map"
    $('#edoubleTypeRow').hide() //disabling Double-point selection on first page load for"Add Map"
    $('#myDropdown .dropdown-menu').on({
        click: function (e) {
            e.stopPropagation()
        },
    })
})
$(function () {
    $('#myDropdown .dropdown-menu').on({
        click: function (e) {
            e.stopPropagation()
        },
    })

    setDatatableProperty('digitalOutTable')
})

function showProgressBar(message) {
    waitingDialog.show(message)
    function disableF5(e) {
        if ((e.which || e.keyCode) == 116) e.preventDefault()
    }
    history.pushState(null, null, location.href)

    //disable back-button, page reload on pressing f5 and prompts if user wants to reload page.
    $(window).on({
        keydown: disableF5,
        popstate: function (event) {
            history.go(1)
        },
        beforeunload: function (event) {
            // Cancel the event
            event.preventDefault() // If you prevent default behavior in Mozilla Firefox prompt will always be shown
            // Chrome requires returnValue to be set
            event.returnValue = ''
        },
    })
}

/* DO Section starts */

function getTableData(colId) {
    return $('#digitalOutTable').DataTable().column(colId).data()
}

$('#allDO_OnBtn').on('click', function (e) {
    console.log(e)
    console.log(getTableData(2))
    const gpios = []
    getTableData(2).map(value => {
        gpios.push(value)
    })
    $.ajax({
        type: 'POST',
        data: {
            ajaxCallDigitalOut: 'toggleAll',
            gpios,
            status: 1,
        },
        success: function (result) {
            waitingDialog.hide()
            if (result !== 'fail') {
                console.log('Updated digital out off')
            } else {
                console.log('Could not update gpio status.')
            }
        },
    })
})

$('#allDO_OffBtn').on('click', function (e) {
    console.log(e)
    console.log(getTableData(2))
    const gpios = []
    getTableData(2).map(value => {
        gpios.push(value)
    })
    $.ajax({
        type: 'POST',
        data: {
            ajaxCallDigitalOut: 'toggleAll',
            gpios,
            status: 0,
        },
        success: function (result) {
            waitingDialog.hide()
            if (result !== 'fail') {
                console.log('Updated digital out on')
            } else {
                console.log('Could not update gpio status.')
            }
        },
    })
})

$('#digitalOutTable #gpioToggle').on('change', function (e) {
    console.log('Toggling ' + $(this).data('gpio-no'))

    const gpio = $(this).data('gpio-no')
    const gpioStatus = $(this).prop('checked') ? 1 : 0

    $.ajax({
        type: 'POST',
        data: {
            ajaxCallDigitalOut: 'toggle',
            gpio,
            gpioStatus,
        },
        success: function (result) {
            waitingDialog.hide()
            if (result !== 'fail') {
                console.log('Updated digital out ' + gpio)
            } else {
                console.log('Could not update gpio status.')
            }
        },
    })
})
function onChangeDOStatus(eTypeID) {
    if ($('#' + eTypeID).val() === '1') {
        $('#edescription').val('4-20 mA')
    } else {
        $('#edescription').val('0-10 V')
    }
}

//checks for editDOModal when clicked outside of modal area and hides it
$(window).on('click', function (event) {
    let modal = $('#editDOModal')[0] //returns the first occurence of DOM element

    if (event.target === modal) {
        $('#' + event.target.id).modal('hide') //$('#editDOModal').hide() freezes the screen so using "modal('hide')"
    }
})

//retrieves aidi device info
function getDODetails(rowid) {
    //ajax call to get modbus device info for particular id
    $.ajax({
        dataType: 'json',
        type: 'post',
        data: {
            getDODetails: rowid,
        }, //
        success: function (jsonData) {
            //assigning values to input elements for modbus edit modal for rwid
            console.log(jsonData)
            $('#erowid').val(jsonData['rowid'])
            $('#egpio').val(jsonData['gpio'])
            $('#eaddress').val(jsonData['do_address'])
            $('#edescription').val(jsonData['description'])
            $('#estatus').bootstrapToggle(
                jsonData['status'] === 1 ? 'on' : 'off'
            )
        },
    })
}

$(function () {
    // disabling page reload onform submit and updates aidi
    $('#editDOModalForm').on('submit', function (event) {
        event.preventDefault()

        var formValues = $('#editDOModalForm').serializeArray()
        console.log($('#editDOModalForm #estatus').prop('checked'))
        const status = $('#editDOModalForm #estatus').prop('checked')
        console.log(status)
        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxDOCall',
            value: 'edit',
        })

        //first index is do status
        if (status) {
            formValues[0].value = 1
        } else {
            formValues.push({ name: 'estatus', value: 0 })
        }

        console.log(formValues)
        $.ajax({
            //dataType: "json", /* enable this to get json */
            type: 'post',
            data: formValues, //$("#editModbusModalForm").serialize(), //form serialize will send all the data to the server side in json formate, so there is no need to send data seperately.
            success: function (data) {
                if (data === 'fail') {
                    alert('Could not update modbus device.')
                } else {
                    refreshTable(
                        'editDOModal',
                        'doView',
                        'digitalOutTable',
                        data
                    )
                }
            },
        })
    })
})

/* DO Section ends */

function closed() {
    window.location.href = 'digitalOut.php'
}
