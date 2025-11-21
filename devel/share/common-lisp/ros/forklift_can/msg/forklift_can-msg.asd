
(cl:in-package :asdf)

(defsystem "forklift_can-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "ForkliftStatus" :depends-on ("_package_ForkliftStatus"))
    (:file "_package_ForkliftStatus" :depends-on ("_package"))
  ))