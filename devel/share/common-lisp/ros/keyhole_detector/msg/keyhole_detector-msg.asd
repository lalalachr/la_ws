
(cl:in-package :asdf)

(defsystem "keyhole_detector-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "ControlCommand" :depends-on ("_package_ControlCommand"))
    (:file "_package_ControlCommand" :depends-on ("_package"))
    (:file "ControllerState" :depends-on ("_package_ControllerState"))
    (:file "_package_ControllerState" :depends-on ("_package"))
    (:file "KeyholePairResult" :depends-on ("_package_KeyholePairResult"))
    (:file "_package_KeyholePairResult" :depends-on ("_package"))
    (:file "KeyholeResult" :depends-on ("_package_KeyholeResult"))
    (:file "_package_KeyholeResult" :depends-on ("_package"))
  ))