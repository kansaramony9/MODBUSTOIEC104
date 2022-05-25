<?php

class Login
{

    public function __construct()
    {

    }

    public function index()
    {

        $this->view->render('index');
    }

    public function run()
    {
        $this->model->run();

    }

    /* logging out the user */
    public function logout()
    {
        Session::destroy();
        header('location: index');
        exit;
    }

}
