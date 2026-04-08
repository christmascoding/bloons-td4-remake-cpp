package ninjakiwi.mynk
{
   import flash.utils.*;
   
   public class UserData
   {
      
      private static const propertyNames:Object = {
         "xp":"gxp",
         "cash":"gcash",
         "level":"glevel",
         "number":"gnum",
         "_stuffEncoded":"data"
      };
      
      public var xp:Number;
      
      public var cash:int;
      
      public var level:int;
      
      public var number:Number;
      
      public var stuff:Object;
      
      private var _stuffEncoded:String;
      
      public function UserData(param1:Object = null)
      {
         super();
         this.xp = 0;
         this.cash = 0;
         this.level = 0;
         this.number = 0;
         this.stuff = {};
         if(param1 != null)
         {
            this.readObject(param1);
         }
      }
      
      public function writeObject() : Object
      {
         var _loc2_:String = null;
         var _loc3_:String = null;
         this.validateStuff();
         this._stuffEncoded = this.encodeObject(this.stuff);
         var _loc1_:Object = {};
         for(_loc2_ in propertyNames)
         {
            _loc3_ = propertyNames[_loc2_];
            _loc1_[_loc3_] = this[_loc2_];
         }
         this._stuffEncoded = null;
         return _loc1_;
      }
      
      public function readObject(param1:Object) : void
      {
         var thisProperty:String = null;
         var objProperty:String = null;
         var object:Object = param1;
         this._stuffEncoded = null;
         for(thisProperty in propertyNames)
         {
            objProperty = propertyNames[thisProperty];
            if(objProperty in object)
            {
               this[thisProperty] = object[objProperty];
            }
         }
         try
         {
            this.stuff = this.decodeObject(this._stuffEncoded);
         }
         catch(err:Error)
         {
         }
         finally
         {
            this._stuffEncoded = null;
         }
      }
      
      private function encodeObject(param1:Object) : String
      {
         var _loc2_:ByteArray = new ByteArray();
         _loc2_.writeObject(param1);
         _loc2_.compress();
         _loc2_.position = 0;
         return Base64.encode(_loc2_);
      }
      
      private function decodeObject(param1:String) : Object
      {
         var _loc2_:ByteArray = Base64.decode(param1);
         _loc2_.uncompress();
         _loc2_.position = 0;
         return _loc2_.readObject();
      }
      
      private function validateStuff() : void
      {
         if(this.stuff == null)
         {
            this.stuff = {};
         }
      }
      
      public function isBlank() : Boolean
      {
         return this.equals(new UserData());
      }
      
      public function equals(param1:UserData) : Boolean
      {
         return this.xp == param1.xp && this.cash == param1.cash && this.level == param1.level && this.number == param1.number && Boolean(this.objectEquals(this.stuff,param1.stuff));
      }
      
      private function objectEquals(param1:Object, param2:Object) : Boolean
      {
         if(param1 == null)
         {
            return param2 == null;
         }
         if(param1 is int || param1 is Number || param1 is String || param1 is Boolean)
         {
            return param1 === param2;
         }
         if(param1 is Array)
         {
            return param2 is Array && Boolean(this.objectIsSubset(param1,param2)) && Boolean(this.objectIsSubset(param2,param1));
         }
         if(param1 is Vector.<int>)
         {
            return param2 is Vector.<int> && Boolean(this.objectIsSubset(param1,param2)) && Boolean(this.objectIsSubset(param2,param1));
         }
         if(param1 is Vector.<uint>)
         {
            return param2 is Vector.<uint> && Boolean(this.objectIsSubset(param1,param2)) && Boolean(this.objectIsSubset(param2,param1));
         }
         if(param1 is Vector.<Number>)
         {
            return param2 is Vector.<Number> && Boolean(this.objectIsSubset(param1,param2)) && Boolean(this.objectIsSubset(param2,param1));
         }
         if(param1 is Vector.<*>)
         {
            return param2 is Vector.<*> && Boolean(this.objectIsSubset(param1,param2)) && Boolean(this.objectIsSubset(param2,param1));
         }
         if(String(param1) == "[object Object]")
         {
            return String(param2) == "[object Object]" && Boolean(this.objectIsSubset(param1,param2)) && Boolean(this.objectIsSubset(param2,param1));
         }
         return false;
      }
      
      private function objectIsSubset(param1:Object, param2:Object) : Boolean
      {
         var key:* = undefined;
         var a:Object = param1;
         var b:Object = param2;
         try
         {
            for(key in a)
            {
               if(!this.objectEquals(a[key],b[key]))
               {
                  return false;
               }
            }
         }
         catch(err:Error)
         {
            §§push(err);
            §§push(err);
            var _temp_1:* = §§pop();
            _temp_1.§§slot[1] = §§pop();
            return false;
         }
         return true;
      }
   }
}

