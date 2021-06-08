//reloads table on modal submit
function refreshTable(modalID, tableHTMLDivID, tableID, tableHTML) {
    modalID !== '' && $('#' + modalID).modal('hide')

    $('#' + tableHTMLDivID).empty()
    $('#' + tableHTMLDivID).html(tableHTML)
    setDatatableProperty(tableID)
}

// const DI_GPIOS = ['145', '146', '147', '148']
// const DIGITAL_INPUTS = () => DI_GPIOS.map((gpioNo,index) =>{
//     return {id : index,gpio:`gpio${gpioNo},`}
// })
function setDatatableProperty(id, data) {
    $('#digitalInputTable').DataTable({
        destroy: true,
        data: Object.values(data),
        columns: [
            {
                data: 'id',
                name: 'id',
                title: 'Id',
            },
            {
                data: 'gpio',
                name: 'gpio',
                orderable: true,
                title: 'GPIO',
            },

            {
                data: null,
                name: 'status',
                title: 'status',
                searchable: false,
                sortable: false,
                className: 'text-center py-0 align-middle',
                render: function (data, type, full, meta) {
                    // data contains current row json data
                    // meta contains current row & column id
                    // add edit and delete button to last rouw
                    const htmlStr = `
                        <input type="checkbox" 
                            id="diStatus"
                            data-gpio-no=${data.gpio}
                            ${data.status === '0' ? 'checked' : ''}
                            data-toggle="toggle" 
                            data-onstyle="success" 
                            data-offstyle="danger" 
                            title="toggle"/>
                        `
                    return htmlStr
                },
            },
        ],
        responsive: true,

        // responsive: false,
        // lengthChange: false,
        // autoWidth: false,
        searching: true,
        sortable: true,
        paging: false,
        info: true,
    })

    $('#digitalInputTable #diStatus').bootstrapToggle('disable')
}

$('#digitalInputTable #diStatus').on('change', function (e) {
    e.preventDefault()
})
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

//checks for editDOModal when clicked outside of modal area and hides it
$(window).on('click', function (event) {
    let modal = $('#editDOModal')[0] //returns the first occurence of DOM element

    if (event.target === modal) {
        $('#' + event.target.id).modal('hide') //$('#editDOModal').hide() freezes the screen so using "modal('hide')"
    }
})

//retrieves aidi device info
function getDigitalInputs() {
    console.log('Getting dis')

    return new Promise((resolve, reject) => {
        //ajax call to get modbus device info for particular id
        $.ajax({
            // dataType: 'json',
            type: 'post',
            data: {
                ajaxCallDigitalInput: 'getDIDetails',
            }, //
            success: function (jsonData) {
                resolve(JSON.parse(jsonData))
            },
        })
    })
}

$(function () {
    //initialize di table
    getDigitalInputs()
        .then(response => {
            console.log('initialize async')
            console.log(response)
            setDatatableProperty('digitalInputTable', response)
        })
        .catch(error => {
            console.error(error)
        })

    setInterval(() => {
        getDigitalInputs()
            .then(response => {
                console.log('setinterval then async')
                $.each(response, function (key, item) {
                    console.log(item)
                    const toggleStatus = item.status === '0' ? 'on' : 'off'

                    console.log(
                        $('input[data-gpio-no=' + item.gpio + ']').prop(
                            'checked'
                        )
                    )
                    $('input[data-gpio-no=' + item.gpio + ']').bootstrapToggle(
                        'enable'
                    )
                    $('input[data-gpio-no=' + item.gpio + ']').bootstrapToggle(
                        toggleStatus
                    )
                    $('input[data-gpio-no=' + item.gpio + ']').bootstrapToggle(
                        'disable'
                    )
                })
            })
            .catch(error => {
                console.error(error)
            })
    }, 3000)
})

/* DO Section ends */

function closed() {
    window.location.href = 'digitalOut.php'
}
